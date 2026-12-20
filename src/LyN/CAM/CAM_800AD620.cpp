// Effects (EFF), packet D0123: Lightning IFV accessors, Line effect (FirstInit, load, IFV accessors),
// the load callback p_Callback_LoadEFF, EFF::Load, fn_800ADD3C and EFF::ApplyAlways.
#include "LyN/lyn.h"

class EFF;
struct OBJ;
struct MDF;
struct LOA_tt_Ref { char pad0[4]; long f4; EFF* f8; };
struct MTH_tt_Box;

struct K3D_material { static void p_Callback_LoadMaterial(LOA_tt_Ref* ref); };
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* box, unsigned char* p);

class K3D_GraphicInstance_ {         // EFF+0x6C (K3D graphic instance embedded in EFF)
public:
    virtual void fv0();
    virtual void SetMatrix(void* m);  // slot 1 (+0x0C)
};

struct EFF_LightImpl {               // EFF+0x234 for type 3 (Lightning), 0x44 bytes
    float time;                      // 0x00
    unsigned long count;             // 0x04
    void* items;                     // 0x08
    unsigned long cap;               // 0x0C (IFVSeti id 0x64, clamped to 1000)
    unsigned long u10;               // 0x10 (IFVSeti id 0x65)
    unsigned long u14;               // 0x14 (IFVSeti id 0x66)
    float f18;                       // 0x18 (IFVSetf id 0x64)
    float f1c;                       // 0x1C (IFVSetf id 0x65)
    MTH_tt_Vector3 v20;              // 0x20 (IFVSetv id 0x64)
    MTH_tt_Vector3 v2c;              // 0x2C (IFVSetv id 0x65)
    MTH_tt_Vector3 v38;              // 0x38 (IFVSetv id 0x66)
};

struct EFF_LineImpl {                // EFF+0x234 for type 2 (Line), 0x2C bytes
    MTH_tt_Vector3 v0;               // 0x00 (IFVSetv id 0x64)
    MTH_tt_Vector3 vc;               // 0x0C (IFVSetv id 0x65)
    MTH_tt_Vector3 v18;              // 0x18 (IFVSetv id 0x66)
    unsigned long l24;               // 0x24 (IFVSeti id 0x64)
    float f28;                       // 0x28 (IFVSetf id 0x64)
};

extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void fn_8002CE84(void* dst, void* cursor, long kind, long flags);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" unsigned char fn_8002C964(void* cursor, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" void* fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, long b);
extern "C" unsigned long* fn_801216E8(EFF* node, unsigned long* cur, long n);
extern "C" void fn_801217E8(EFF* node, long n);
extern "C" void fn_800ACA24(EFF* self, unsigned short v);
extern "C" void fn_800ACCB8(EFF* self);
extern "C" void fn_8022B144(void* p, void* universe, long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern char lbl_804A807C[0x480];
extern void* lbl_8054DD80;

class EFF {
public:
    virtual void fv0(long);

    void Lightning_IFVSeti(long id, long v);
    long Lightning_IFVGeti(long id);
    void Lightning_IFVSetf(long id, float v);
    float Lightning_IFVGetf(long id);
    void Lightning_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Lightning_IFVGetv(long id);
    void Lightning_Prepare_K3DRender();
    unsigned long* Lightning_Load(unsigned long* p);
    unsigned long* Lasso_Load(unsigned long* p);
    unsigned long* Flare_Load(unsigned long* p);
    void Lasso_Prepare_K3DRender();
    void Flare_Prepare_K3DRender();

    unsigned long* Line_Load(unsigned long* p);
    void Line_Destroy();
    void Line_FirstInit();
    void Line_IFVSeti(long id, long v);
    long Line_IFVGeti(long id);
    void Line_IFVSetf(long id, float v);
    float Line_IFVGetf(long id);
    void Line_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Line_IFVGetv(long id);

    EFF* spo_GetNewEFFInstance(OBJ* obj, MDF* mdf);
    static EFF* p_Callback_LoadEFF(LOA_tt_Ref* ref);
    long Load(OBJ* obj, unsigned long id, void** slot);
    void ApplyAlways();

    // fields (offsets from the asm)
    char pad04[0x4];                 // 0x04..0x07
    unsigned short u8;               // 0x08
    char pad0a[0xe];                 // 0x0A..0x17
    void* desc;                      // 0x18
    char pad1c[0x28];                // 0x1C..0x43
    char box44[0xc];                 // 0x44..0x4F (MTH_tt_Box, used by address)
    MTH_tt_Vector3 v50;              // 0x50
    MTH_tt_Vector3 v5c;              // 0x5C
    char pad68[0x4];                 // 0x68..0x6B
    char pad6c[0x4];                 // 0x6C..0x6F (K3D_GraphicInstance_ at +0x6C)
    void* field70;                   // 0x70
    char pad74[0xc];                 // 0x74..0x7F
    void* p80;                       // 0x80
    char pad84[0xa8];                // 0x84..0x12B
    void* p12c;                      // 0x12C (K3D material / table)
    char pad130[0x9];                // 0x130..0x138
    unsigned char b139;              // 0x139
    char pad13a[0x4];                // 0x13A..0x13D
    unsigned char b13e;              // 0x13E
    char pad13f[0xe9];               // 0x13F..0x227
    unsigned short type228;          // 0x228
    unsigned short idx22a;           // 0x22A
    unsigned short f22c;             // 0x22C
    char pad22e[0x6];                // 0x22E..0x233
    void* impl234;                   // 0x234
};

void EFF::Lightning_IFVSeti(long id, long v) {
    switch (id) {
    case 0x64: {
        long c = 1000;
        if ((unsigned long)v <= 1000) c = v;
        ((EFF_LightImpl*)impl234)->cap = c;
        break;
    }
    case 0x65: ((EFF_LightImpl*)impl234)->u10 = v; break;
    case 0x66: ((EFF_LightImpl*)impl234)->u14 = v; break;
    }
}

long EFF::Lightning_IFVGeti(long id) {
    switch (id) {
    case 0x64: return ((EFF_LightImpl*)impl234)->cap;
    case 0x65: return ((EFF_LightImpl*)impl234)->u10;
    case 0x66: return ((EFF_LightImpl*)impl234)->u14;
    }
    return 0;
}

void EFF::Lightning_IFVSetf(long id, float v) {
    switch (id) {
    case 0x64: ((EFF_LightImpl*)impl234)->f18 = v; break;
    case 0x65: ((EFF_LightImpl*)impl234)->f1c = v; break;
    }
}

float EFF::Lightning_IFVGetf(long id) {
    switch (id) {
    case 0x64: return ((EFF_LightImpl*)impl234)->f18;
    case 0x65: return ((EFF_LightImpl*)impl234)->f1c;
    }
    return 0.0f;
}

void EFF::Lightning_IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0x64: MTH_M_VecCopy(&((EFF_LightImpl*)impl234)->v20, v); break;
    case 0x65: MTH_M_VecCopy(&((EFF_LightImpl*)impl234)->v2c, v); break;
    case 0x66: MTH_M_VecCopy(&((EFF_LightImpl*)impl234)->v38, v); break;
    }
}

MTH_tt_Vector3* EFF::Lightning_IFVGetv(long id) {
    switch (id) {
    case 0x64: return &((EFF_LightImpl*)impl234)->v20;
    case 0x65: return &((EFF_LightImpl*)impl234)->v2c;
    case 0x66: return &((EFF_LightImpl*)impl234)->v38;
    }
    return 0;
}

unsigned long* EFF::Line_Load(unsigned long* p) {
    unsigned long* cur = p;
    fn_8002CE84(impl234, &cur, 2, 0);
    fn_8002CE84((char*)impl234 + 0xc, &cur, 2, 0);
    fn_8002CE84((char*)impl234 + 0x18, &cur, 2, 0);
    ((EFF_LineImpl*)impl234)->l24 = fn_8002CCDC(&cur, 2, 0, 0);
    ((EFF_LineImpl*)impl234)->f28 = fn_8002CE54(&cur, 2, 0);
    return cur;
}

void EFF::Line_Destroy() {
    fn_800403C4(&lbl_804A807C, impl234);
    impl234 = 0;
}

// Same paired-single copy as MTH_M_VecCopy, with a compiler-allocated register instead of a named f0.
#define EFF_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

void EFF::Line_FirstInit() {
    if (f22c & 1) {
        fn_80017540((MTH_tt_Vector3*)impl234, 0.0f, 0.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)impl234 + 0xc), 5.0f, 0.0f, 0.0f);
    } else {
        // Start at the owner's position, end 5 units along its X axis (matrix row at +0x40).
        register float s;
        char* d = fn_8006D108(desc, 1, 1);
        EFF_M_VecCopyR((MTH_tt_Vector3*)impl234, (MTH_tt_Vector3*)(d + 0x80));
        d = fn_8006D108(desc, 1, 1);
        EFF_M_VecCopyR((MTH_tt_Vector3*)((char*)impl234 + 0xc), (MTH_tt_Vector3*)(d + 0x80));
        s = 5.0f;
        d = fn_8006D108(desc, 1, 1);
        {
            register MTH_tt_Vector3* src = (MTH_tt_Vector3*)(d + 0x40);
            register MTH_tt_Vector3* dst = (MTH_tt_Vector3*)((char*)impl234 + 0xc);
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
    fn_80017540((MTH_tt_Vector3*)((char*)impl234 + 0x18), 0.0f, 0.0f, 1.0f);
    ((EFF_LineImpl*)impl234)->f28 = 0.1f;
    ((EFF_LineImpl*)impl234)->l24 = (unsigned long)-1;
}

void EFF::Line_IFVSeti(long id, long v) {
    if (id != 0x64) return;
    ((EFF_LineImpl*)impl234)->l24 = v;
}

long EFF::Line_IFVGeti(long id) {
    if (id == 0x64) return ((EFF_LineImpl*)impl234)->l24;
    return 0;
}

void EFF::Line_IFVSetf(long id, float v) {
    if (id != 0x64) return;
    ((EFF_LineImpl*)impl234)->f28 = v;
}

float EFF::Line_IFVGetf(long id) {
    if (id == 0x64) return ((EFF_LineImpl*)impl234)->f28;
    return 0.0f;
}

void EFF::Line_IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0x64: MTH_M_VecCopy(&((EFF_LineImpl*)impl234)->v0, v); break;
    case 0x65: MTH_M_VecCopy(&((EFF_LineImpl*)impl234)->vc, v); break;
    case 0x66: MTH_M_VecCopy(&((EFF_LineImpl*)impl234)->v18, v); break;
    }
}

MTH_tt_Vector3* EFF::Line_IFVGetv(long id) {
    switch (id) {
    case 0x64: return &((EFF_LineImpl*)impl234)->v0;
    case 0x65: return &((EFF_LineImpl*)impl234)->vc;
    case 0x66: return &((EFF_LineImpl*)impl234)->v18;
    }
    return 0;
}

EFF* EFF::p_Callback_LoadEFF(LOA_tt_Ref* ref) {
    unsigned long* cur;
    unsigned long size;
    cur = (unsigned long*)fn_8003101C(lbl_8054DD80, ref, &size, 0, 0, -1);
    if (cur == 0) return 0;
    // The original leaves the (unused) mdf argument unset: no `li r5,0` before the call. A PC build can pass 0.
    MDF* mdf;
    EFF* self = ref->f8->spo_GetNewEFFInstance(0, mdf);
    cur = fn_801216E8(self, cur, ref->f4);
    if (cur == 0) {
        if (self != 0) self->fv0(1);
        return 0;
    }
    unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
    if (v != 0) {
        fn_800312A4(v, &self->p12c, (void (*)())&K3D_material::p_Callback_LoadMaterial, 0, 0);
    }
    fn_800ACA24(self, fn_8002CC1C(&cur, 2, 0));
    self->idx22a = fn_8002CC1C(&cur, 2, 0);
    self->b139 = fn_8002C964(&cur, 2, 0);
    if (self->u8 >= 2) {
        self->b13e = fn_8002C964(&cur, 2, 0);
    } else {
        self->b13e = 0;
    }
    if (self->u8 >= 1) {
        self->p80 = (void*)fn_8002CCDC(&cur, 2, 0, 0);
    }
    self->f22c = fn_8002CC1C(&cur, 2, 0);
    switch (self->type228) {
    case 2: cur = self->Line_Load(cur); break;
    case 3: cur = self->Lightning_Load(cur); break;
    case 6: cur = self->Lasso_Load(cur); break;
    case 4: cur = self->Flare_Load(cur); break;
    }
    cur = (unsigned long*)MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)self->box44, (unsigned char*)cur);
    fn_801217E8(self, ref->f4);
    return self;
}

long EFF::Load(OBJ* obj, unsigned long id, void** slot) {
    fn_800312A4(id, slot, (void (*)())&EFF::p_Callback_LoadEFF, obj, 0);
    return 1;
}

extern "C" void fn_800ADD3C(EFF* self) {
    if (self->p12c != 0) {
        fn_8022B144(self->p12c, lbl_8054DD80, 0);
    }
    fn_800ACCB8(self);
}

struct EFF_BBoxArg {                 // argument of the field70 virtual (slot +0x10): result + min/max
    MTH_tt_Vector3 out;              // 0x00
    MTH_tt_Vector3 a;                // 0x0C (copy of EFF+0x50)
    MTH_tt_Vector3 b;                // 0x18 (copy of EFF+0x5C)
};
struct EFF_BoundBase { long x; };
struct EFF_Bound : EFF_BoundBase {   // object at EFF+0x70: vptr at +4
    virtual void fv0();
    virtual void fv1();
    virtual void Get(EFF_BBoxArg* arg);   // vtable +0x10
};

void EFF::ApplyAlways() {
    EFF_BBoxArg arg;
    MTH_M_VecCopy(&arg.a, &v50);
    MTH_M_VecCopy(&arg.b, &v5c);
    if (field70 != 0) {
        ((EFF_Bound*)field70)->Get(&arg);
        ((K3D_GraphicInstance_*)((char*)this + 0x6c))->SetMatrix(0);
    }
    switch (type228) {
    case 3: Lightning_Prepare_K3DRender(); break;
    case 6: Lasso_Prepare_K3DRender(); break;
    case 4: Flare_Prepare_K3DRender(); break;
    }
}
