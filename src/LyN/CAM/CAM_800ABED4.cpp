// Effects (EFF): Reinit / SetInfoToK3D, the Flare_* implementation and the type-dispatching IFV* accessors.
#include "LyN/lyn.h"

class EFF;

class EFF_Sub {                          // object embedded at EFF+0x20 (K3D graphic instance)
public:
    virtual void fv0();
    virtual void SetMatrix(void* m);     // slot 1 (+0x0C), called with EFF+0x6C
};

struct EFF_Desc {                        // EFF+0x18
    void* matrix;                        // 0x00
    char pad04[0x14];
    unsigned long flags;                 // 0x18
};

struct EFF_Table {                       // EFF+0x12C while it holds a table (Reinit)
    unsigned short pad0;
    unsigned short count;                // 0x02
    void** items;                        // 0x04
};

struct EFF_Item {
    char pad[0x18];
    void* value;                         // 0x18
};

struct EFF_FlareImpl {                   // EFF+0x234 for type 4 (Flare)
    MTH_tt_Vector3 v0;                   // 0x00
    MTH_tt_Vector3 v1;                   // 0x0C
    float f18, f1c, f20, f24, f28, f2c;  // 0x18..0x2F
    unsigned char b30, b31, b32;         // 0x30..0x32
    char pad33;
    unsigned char b34;                   // 0x34
    char pad35[3];
    long w38;                            // 0x38
    long w3c;                            // 0x3C
};

extern "C" void fn_801210A4(EFF* self);
extern "C" void fn_800AD4D8(EFF* self);
extern "C" void fn_801384DC(EFF* self);
extern "C" void fn_801384E0(EFF* self);
extern "C" void fn_800ACA24(EFF* self, unsigned short v);
extern "C" void fn_801109FC(void* obj, long, long);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8002CE84(void* dst, void* cursor, long kind, long flags);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" unsigned char fn_8002C964(void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
void LOA_AddRefToAddress(void* p, long n);
extern char lbl_804A807C[0x480];

class EFF {
public:
    virtual void fv0();  virtual void fv1();  virtual void fv2();  virtual void fv3();  virtual void fv4();
    virtual void fv5();  virtual void fv6();  virtual void fv7();  virtual void fv8();  virtual void fv9();
    virtual void fv10(); virtual void fv11(); virtual void fv12(); virtual void fv13(); virtual void fv14();
    virtual void fv15(); virtual void fv16(); virtual void fv17(); virtual void fv18(); virtual void fv19();
    virtual void fv20(); virtual void fv21();

    void Reinit();
    void SetInfoToK3D();
    void Flare_Destroy();
    void Flare_FirstInit();
    void Flare_Prepare_K3DRender();
    unsigned long* Flare_Load(unsigned long* p);
    void Flare_IFVSeti(long id, long v);
    long Flare_IFVGeti(long id);
    void Flare_IFVSetf(long id, float v);
    float Flare_IFVGetf(long id);
    void Flare_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Flare_IFVGetv(long id);

    void Lightning_Apply();
    void Lightning_IFVSeti(long id, long v);
    long Lightning_IFVGeti(long id);
    void Lightning_IFVSetf(long id, float v);
    float Lightning_IFVGetf(long id);
    void Lightning_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Lightning_IFVGetv(long id);

    void Line_IFVSeti(long id, long v);
    long Line_IFVGeti(long id);
    void Line_IFVSetf(long id, float v);
    float Line_IFVGetf(long id);
    void Line_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Line_IFVGetv(long id);

    void Lasso_IFVSeti(long id, long v);
    long Lasso_IFVGeti(long id);
    void Lasso_IFVSetf(long id, float v);
    float Lasso_IFVGetf(long id);
    void Lasso_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Lasso_IFVGetv(long id);

    void IFVSeti(long id, long v);
    long IFVGeti(long id);
    void IFVSetf(long id, float v);
    float IFVGetf(long id);
    void IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* IFVGetv(long id);
    void IFVSetmat(long id, K3D_material* m);

    // fields (offsets from the asm)
    char pad04[0x14];                    // 0x04..0x17
    EFF_Desc* desc;                      // 0x18
    char pad1c[0x4];                     // 0x1C..0x1F
    EFF_Sub sub20;                       // 0x20 (its address is stored at 0x124)
    char pad24[0x2c];                    // 0x24..0x4F
    MTH_tt_Vector3 v50;                  // 0x50 (IFVSetv id 0x96)
    MTH_tt_Vector3 v5c;                  // 0x5C (IFVSetv id 0x97)
    char pad68[0x04];                    // 0x68..0x6B
    char pad6c[0x10];                    // 0x6C..0x7B (matrix passed to sub20.SetMatrix)
    void* p7c;                           // 0x7C
    char pad80[0xa4];                    // 0x80..0x123
    void* p124;                          // 0x124 (= &sub20)
    char pad128[0x4];                    // 0x128..0x12B
    void* p12c;                          // 0x12C (K3D material / table)
    char pad130[0x9];                    // 0x130..0x138
    unsigned char b139;                  // 0x139
    char pad13a[0xba];                   // 0x13A..0x1F3
    void* p1f4;                          // 0x1F4
    char pad1f8[0x4];                    // 0x1F8..0x1FB
    void* p1fc;                          // 0x1FC
    char pad200[0x14];                   // 0x200..0x213
    unsigned short u214;                 // 0x214
    unsigned short u216;                 // 0x216
    char pad218[0x10];                   // 0x218..0x227
    unsigned short type228;              // 0x228
    unsigned short idx22a;               // 0x22A
    char pad22c[0x8];                    // 0x22C..0x233
    void* impl234;                       // 0x234 (per-type implementation object)
};

extern "C" void fn_800ABED4(EFF* self) {
    switch (self->type228) {
    case 3: self->Lightning_Apply(); break;
    case 6: fn_801384E0(self); break;
    }
}

void EFF::Reinit() {
    fn_801210A4(this);
    SetInfoToK3D();
    sub20.SetMatrix((char*)this + 0x6c);
    if (p12c != 0) {
        if ((unsigned long)idx22a >= (unsigned long)((EFF_Table*)p12c)->count) {
            idx22a = (unsigned short)(((EFF_Table*)p12c)->count - 1);
        }
        EFF_Item* it = (EFF_Item*)((EFF_Table*)p12c)->items[idx22a];
        if (it != 0) {
            p7c = it->value;
        }
    }
    fv15();
}

void EFF::SetInfoToK3D() {
    switch (type228) {
    case 2:
        p1f4 = impl234;
        break;
    case 3:
        p1f4 = impl234;
        fn_800AD4D8(this);
        break;
    case 6:
        p1f4 = impl234;
        fn_801384DC(this);
        break;
    case 4:
        p1f4 = impl234;
        break;
    }
    p124 = &sub20;
    EFF_Desc* d = desc;
    if (d->flags & 0x08000000) {
        fn_801109FC(d, 1, 1);
    }
    p1fc = d->matrix;
    u216 = type228;
    u214 = idx22a;
}

void EFF::Flare_Destroy() {
    fn_800403C4(&lbl_804A807C, impl234);
    impl234 = 0;
}

void EFF::Flare_FirstInit() {
    ((EFF_FlareImpl*)impl234)->f18 = 1.0f;
    ((EFF_FlareImpl*)impl234)->f1c = 0.8f;
    ((EFF_FlareImpl*)impl234)->f20 = 0.0f;
    ((EFF_FlareImpl*)impl234)->f24 = 1.0f;
    ((EFF_FlareImpl*)impl234)->f28 = 1.0f;
    ((EFF_FlareImpl*)impl234)->b30 = 12;
    ((EFF_FlareImpl*)impl234)->b31 = 0;
    ((EFF_FlareImpl*)impl234)->b32 = 1;
    ((EFF_FlareImpl*)impl234)->w38 = -1;
    ((EFF_FlareImpl*)impl234)->w3c = 0;
}

void EFF::Flare_Prepare_K3DRender() {
    EFF_Desc* d = desc;
    if (d->flags & 0x08000000) {
        fn_801109FC(d, 1, 1);
    }
    p1fc = d->matrix;
    u216 = type228;
}

unsigned long* EFF::Flare_Load(unsigned long* p) {
    unsigned long* cur = p;
    fn_8002CE84(impl234, &cur, 2, 0);
    fn_8002CE84(&((EFF_FlareImpl*)impl234)->v1, &cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->f18 = fn_8002CE54(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->f1c = fn_8002CE54(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->f20 = fn_8002CE54(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->f24 = fn_8002CE54(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->f28 = fn_8002CE54(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->f2c = fn_8002CE54(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->b30 = fn_8002C964(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->b31 = fn_8002C964(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->b32 = fn_8002C964(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->b34 = fn_8002C964(&cur, 2, 0);
    ((EFF_FlareImpl*)impl234)->w38 = fn_8002CCDC(&cur, 2, 0, 0);
    ((EFF_FlareImpl*)impl234)->w3c = fn_8002CCDC(&cur, 2, 0, 0);
    return cur;
}

void EFF::Flare_IFVSeti(long id, long v) {
    switch (id) {
    case 0x64: ((EFF_FlareImpl*)impl234)->w38 = v; break;
    case 0x65: ((EFF_FlareImpl*)impl234)->w3c = v; break;
    case 0x66: ((EFF_FlareImpl*)impl234)->b31 = (unsigned char)v; break;
    case 0x67: ((EFF_FlareImpl*)impl234)->b30 |= (unsigned char)v; break;
    case 0x68: ((EFF_FlareImpl*)impl234)->b30 &= (unsigned char)~v; break;
    case 0x69: ((EFF_FlareImpl*)impl234)->b32 = (unsigned char)v; break;
    }
}

long EFF::Flare_IFVGeti(long id) {
    switch (id) {
    case 0x64: return ((EFF_FlareImpl*)impl234)->w38;
    case 0x65: return ((EFF_FlareImpl*)impl234)->w3c;
    case 0x66: return ((EFF_FlareImpl*)impl234)->b31;
    case 0x67: return ((EFF_FlareImpl*)impl234)->b30;
    case 0x68: return ((EFF_FlareImpl*)impl234)->b30;
    case 0x69: return ((EFF_FlareImpl*)impl234)->b32;
    }
    return 0;
}

void EFF::Flare_IFVSetf(long id, float v) {
    switch (id) {
    case 0x64: ((EFF_FlareImpl*)impl234)->f18 = v; break;
    case 0x65: ((EFF_FlareImpl*)impl234)->f1c = v; break;
    case 0x66: ((EFF_FlareImpl*)impl234)->f20 = v; break;
    case 0x67: ((EFF_FlareImpl*)impl234)->f24 = v; break;
    case 0x68: ((EFF_FlareImpl*)impl234)->f28 = v; break;
    case 0x69: ((EFF_FlareImpl*)impl234)->f2c = v; break;
    }
}

float EFF::Flare_IFVGetf(long id) {
    switch (id) {
    case 0x64: return ((EFF_FlareImpl*)impl234)->f18;
    case 0x65: return ((EFF_FlareImpl*)impl234)->f1c;
    case 0x66: return ((EFF_FlareImpl*)impl234)->f20;
    case 0x67: return ((EFF_FlareImpl*)impl234)->f24;
    case 0x68: return ((EFF_FlareImpl*)impl234)->f28;
    case 0x69: return ((EFF_FlareImpl*)impl234)->f2c;
    }
    return 0.0f;
}

void EFF::Flare_IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0x64: MTH_M_VecCopy(&((EFF_FlareImpl*)impl234)->v0, v); break;
    case 0x65: MTH_M_VecCopy(&((EFF_FlareImpl*)impl234)->v1, v); break;
    }
}

MTH_tt_Vector3* EFF::Flare_IFVGetv(long id) {
    switch (id) {
    case 0x64: return &((EFF_FlareImpl*)impl234)->v0;
    case 0x65: return &((EFF_FlareImpl*)impl234)->v1;
    }
    return 0;
}

void EFF::IFVSeti(long id, long v) {
    switch (id) {
    case 1: fn_800ACA24(this, (unsigned short)v); return;
    case 2: idx22a = (unsigned short)v; return;
    case 3: b139 = (unsigned char)v; return;
    }
    switch (type228) {
    case 2: Line_IFVSeti(id, v); return;
    case 3: Lightning_IFVSeti(id, v); return;
    case 6: Lasso_IFVSeti(id, v); return;
    case 4: Flare_IFVSeti(id, v); return;
    }
}

long EFF::IFVGeti(long id) {
    switch (id) {
    case 1: return type228;
    case 2: return idx22a;
    case 3: return b139;
    }
    switch (type228) {
    case 2: return Line_IFVGeti(id);
    case 3: return Lightning_IFVGeti(id);
    case 6: return Lasso_IFVGeti(id);
    case 4: return Flare_IFVGeti(id);
    }
    return 0;
}

void EFF::IFVSetf(long id, float v) {
    switch (type228) {
    case 2: Line_IFVSetf(id, v); return;
    case 3: Lightning_IFVSetf(id, v); return;
    case 6: Lasso_IFVSetf(id, v); return;
    case 4: Flare_IFVSetf(id, v); return;
    }
}

float EFF::IFVGetf(long id) {
    switch (type228) {
    case 2: return Line_IFVGetf(id);
    case 3: return Lightning_IFVGetf(id);
    case 6: return Lasso_IFVGetf(id);
    case 4: return Flare_IFVGetf(id);
    }
    return 0.0f;
}

void EFF::IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0x96: MTH_M_VecCopy(&v50, v); break;
    case 0x97: MTH_M_VecCopy(&v5c, v); break;
    }
    switch (type228) {
    case 2: Line_IFVSetv(id, v); return;
    case 3: Lightning_IFVSetv(id, v); return;
    case 6: Lasso_IFVSetv(id, v); return;
    case 4: Flare_IFVSetv(id, v); return;
    }
}

MTH_tt_Vector3* EFF::IFVGetv(long id) {
    switch (type228) {
    case 2: return Line_IFVGetv(id);
    case 3: return Lightning_IFVGetv(id);
    case 6: return Lasso_IFVGetv(id);
    case 4: return Flare_IFVGetv(id);
    }
    return 0;
}

void EFF::IFVSetmat(long id, K3D_material* m) {
    if (p12c != 0) {
        fn_8022A8A8(p12c);
    }
    p12c = m;
    if (m != 0) {
        LOA_AddRefToAddress(m, 1);
    }
}
