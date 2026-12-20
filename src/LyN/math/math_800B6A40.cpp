// LIG (light) instance accessors, factory, destruction and parameter clamping, engine functions
// 0x800B6A40-0x800B7664 (packet D0265, part of a larger TU).
// Layout (from the asm): vptr +0x00 (lbl_8044D388), u16 +0x0A (9, set by the ctor), owner +0x18 (set by
// spo_GetNewLIGInstance), K3D_LightInstance +0x20 (K3D_light at +0xB8 of it = +0xD8: kind byte at +0xD8),
// float +0xE8, per-kind parameter block pointer +0xF0.
#include "LyN/lyn.h"

extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_8026B4FC(void* p);
extern "C" void* __ct__17K3D_LightInstanceFv(void* self);
extern "C" void* fn_802653E0(void* self, long flag);
extern "C" void Duplicate__17K3D_LightInstanceFRC17K3D_LightInstance(void* dst, const void* src);
extern "C" void fn_800B7A34(void* self);
extern char lbl_804A807C[0x480];
extern char lbl_8044D388[0xf8];          // LIG vtable
extern "C" void* __ct__3LIGFv(void* self);

struct K3D_GraphicInstance;
class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;

struct K3D_tt_LightOmni_;
struct K3D_tt_LightDirectAttenuate_;
struct K3D_tt_LightMultiDirectAttenuate;
struct K3D_tt_LightSpot_;
struct K3D_tt_LightBoxDir_;
struct K3D_tt_LightBoxEnv_;
struct K3D_tt_LightSphereEnv_;

inline float* LIG_F(void* base, long off) { return (float*)((char*)base + off); }

struct LIG {
    virtual ~LIG();
    virtual void fv1();  virtual void fv2();  virtual void fv3();  virtual void fv4();  virtual void fv5();
    virtual void fv6();  virtual void fv7();  virtual void fv8();  virtual void fv9();  virtual void fv10();
    virtual void fv11(); virtual void fv12(); virtual void fv13(); virtual void fv14(); virtual void fv15();
    virtual void fv16(); virtual void fv17(); virtual void fv18(); virtual void fv19(); virtual void fv20();
    virtual void fv21(); virtual void fv22(); virtual void fv23(); virtual void fv24();
    virtual void* vf25(void* a, void* b);

    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    void IFVSetf(long id, float value);
    float IFVGetf(long id);
    void IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* IFVGetv(long id);
    LIG* spo_GetNewLIGInstance(OBJ* obj, MDF* mdf);
    LIG* po_GetNewInstance(OBJ* a, MDF* b);
    void Destroy(unsigned long a, unsigned long b);
    void Reinit();
    LIG* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    void CheckParamsOmniRT(K3D_tt_LightOmni_* p);
    void CheckParamsDirectAttenuate(K3D_tt_LightDirectAttenuate_* p);
    void CheckParamsMultiDirectAttenuate(K3D_tt_LightMultiDirectAttenuate* p);
    void CheckParamsSpot(K3D_tt_LightSpot_* p);
    void CheckParamsBoxDir(K3D_tt_LightBoxDir_* p);
    void CheckParamsBoxEnv(K3D_tt_LightBoxEnv_* p);
    void CheckParamsSphereEnv(K3D_tt_LightSphereEnv_* p);

    char pad04[6];                        // 0x04..0x09
    unsigned short u0a;                   // 0x0A (9 after the constructor)
    char pad0c[0xc];                      // 0x0C..0x17
    void* owner;                          // 0x18 (the LIG that created the instance)
    char pad1c[4];                        // 0x1C..0x1F
    char kinst[0xb8];                     // 0x20..0xD7 K3D_LightInstance
    unsigned char kind;                   // 0xD8 light kind (first byte of K3D_light): 0,3,4,6,7,9,10
    char pad_d9[0xf];                     // 0xD9..0xE7
    float f_e8;                           // 0xE8
    char pad_ec[4];                       // 0xEC..0xEF
    void* sub;                            // 0xF0 per-kind parameter block
};

// LIG constructor: base ctor, vptr stored by hand after it (the implicit store would come first), K3D_LightInstance at +0x20, u16 9.
extern "C" void* __ct__3LIGFv(void* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044D388;
    __ct__17K3D_LightInstanceFv((char*)self + 0x20);
    *(unsigned short*)((char*)self + 0xa) = 9;
    return self;
}

// LIG deleting destructor: no vptr store; flag > 0 frees the block.
extern "C" void* __dt__3LIGFv(void* self, short flag) {
    if (self != 0) {
        fn_802653E0((char*)self + 0x20, -1);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Light kind test table (kind byte, parameter offset): 0x1 e8; 0x64 kind 0 +0xC; 0x65 kind 0 +0x1C;
// 0x66 kind 4 +0xC; 0x67 kind 4 +0x1C; 0x68 kind 4 +0x20; 0x69 kind 4 +0x24; 0x96 kind 3 +0xC;
// 0x97 kind 3 +0x1C; 0x12E kind 6 +0x18; 0x190 kind 7 +0xC; 0x191 kind 7 +0x1C; 0x192 kind 7 +0x20;
// 0x1F4 kind 9 +0x0; 0x1F5 kind 9 +0x4; 0x1F6 kind 9 +0x24; 0x258 kind 10 +0x38; 0x259 kind 10 +0x3C.
// (The case BODIES follow the target's order: kind 3 before kind 4, which fixes the jump-table layout.)
void LIG::IFVSetf(long id, float value) {
    switch (id) {
    case 0x1:
        f_e8 = value;
        break;
    case 0x64:
        if (kind != 0) return;
        *LIG_F(sub, 0xc) = value;
        break;
    case 0x65:
        if (kind != 0) return;
        *LIG_F(sub, 0x1c) = value;
        break;
    case 0x96:
        if (kind != 3) return;
        *LIG_F(sub, 0xc) = value;
        break;
    case 0x97:
        if (kind != 3) return;
        *LIG_F(sub, 0x1c) = value;
        break;
    case 0x66:
        if (kind != 4) return;
        *LIG_F(sub, 0xc) = value;
        break;
    case 0x67:
        if (kind != 4) return;
        *LIG_F(sub, 0x1c) = value;
        break;
    case 0x68:
        if (kind != 4) return;
        *LIG_F(sub, 0x20) = value;
        break;
    case 0x69:
        if (kind != 4) return;
        *LIG_F(sub, 0x24) = value;
        break;
    case 0x12e:
        if (kind != 6) return;
        *LIG_F(sub, 0x18) = value;
        break;
    case 0x190:
        if (kind != 7) return;
        *LIG_F(sub, 0xc) = value;
        break;
    case 0x191:
        if (kind != 7) return;
        *LIG_F(sub, 0x1c) = value;
        break;
    case 0x192:
        if (kind != 7) return;
        *LIG_F(sub, 0x20) = value;
        break;
    case 0x1f4:
        if (kind != 9) return;
        *LIG_F(sub, 0x0) = value;
        break;
    case 0x1f5:
        if (kind != 9) return;
        *LIG_F(sub, 0x4) = value;
        break;
    case 0x1f6:
        if (kind != 9) return;
        *LIG_F(sub, 0x24) = value;
        break;
    case 0x258:
        if (kind != 10) return;
        *LIG_F(sub, 0x38) = value;
        break;
    case 0x259:
        if (kind != 10) return;
        *LIG_F(sub, 0x3c) = value;
        break;
    }
    fn_800B7A34(this);
}

float LIG::IFVGetf(long id) {
    switch (id) {
    case 0x1:
        return f_e8;
    case 0x64:
        if (kind != 0) return 0.0f;
        return *LIG_F(sub, 0xc);
    case 0x65:
        if (kind != 0) return 0.0f;
        return *LIG_F(sub, 0x1c);
    case 0x96:
        if (kind != 3) return 0.0f;
        return *LIG_F(sub, 0xc);
    case 0x97:
        if (kind != 3) return 0.0f;
        return *LIG_F(sub, 0x1c);
    case 0x66:
        if (kind != 4) return 0.0f;
        return *LIG_F(sub, 0xc);
    case 0x67:
        if (kind != 4) return 0.0f;
        return *LIG_F(sub, 0x1c);
    case 0x68:
        if (kind != 4) return 0.0f;
        return *LIG_F(sub, 0x20);
    case 0x69:
        if (kind != 4) return 0.0f;
        return *LIG_F(sub, 0x24);
    case 0x12e:
        if (kind != 6) return 0.0f;
        return *LIG_F(sub, 0x18);
    case 0x190:
        if (kind != 7) return 0.0f;
        return *LIG_F(sub, 0xc);
    case 0x191:
        if (kind != 7) return 0.0f;
        return *LIG_F(sub, 0x1c);
    case 0x192:
        if (kind != 7) return 0.0f;
        return *LIG_F(sub, 0x20);
    case 0x1f4:
        if (kind != 9) return 0.0f;
        return *LIG_F(sub, 0x0);
    case 0x1f5:
        if (kind != 9) return 0.0f;
        return *LIG_F(sub, 0x4);
    case 0x1f6:
        if (kind != 9) return 0.0f;
        return *LIG_F(sub, 0x24);
    case 0x258:
        if (kind != 10) return 0.0f;
        return *LIG_F(sub, 0x38);
    case 0x259:
        if (kind != 10) return 0.0f;
        return *LIG_F(sub, 0x3c);
    }
    return 0.0f;
}

void LIG::IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0xc8:
        if (kind != 5) return;
        MTH_M_VecCopy((MTH_tt_Vector3*)sub, v);
        break;
    case 0xc9:
        if (kind != 5) return;
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)sub + 0xc), v);
        break;
    case 0x12c:
        if (kind != 6) return;
        MTH_M_VecCopy((MTH_tt_Vector3*)sub, v);
        break;
    case 0x12d:
        if (kind != 6) return;
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)sub + 0xc), v);
        break;
    }
}

MTH_tt_Vector3* LIG::IFVGetv(long id) {
    switch (id) {
    case 0xc8:
        if (kind != 5) return 0;
        return (MTH_tt_Vector3*)sub;
    case 0xc9:
        if (kind != 5) return 0;
        return (MTH_tt_Vector3*)((char*)sub + 0xc);
    case 0x12c:
        if (kind != 6) return 0;
        return (MTH_tt_Vector3*)sub;
    case 0x12d:
        if (kind != 6) return 0;
        return (MTH_tt_Vector3*)((char*)sub + 0xc);
    }
    return 0;
}

LIG* LIG::spo_GetNewLIGInstance(OBJ* obj, MDF* mdf) {
    LIG* inst;
    if (obj != 0) {
        inst = (LIG*)obj;
    } else {
        inst = (LIG*)fn_800400DC(lbl_804A807C, 0x100, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (inst != 0) {
            inst = (LIG*)__ct__3LIGFv(inst);
        }
    }
    inst->owner = (void*)this;
    return inst;
}

// The asm is a tail call with the arguments shifted: this := a, obj := b.
LIG* LIG::po_GetNewInstance(OBJ* a, MDF* b) {
    return ((LIG*)a)->spo_GetNewLIGInstance((OBJ*)b, b);
}

void LIG::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)kinst, 0, 0);
        fn_80120F5C(this, a, b);
        if (a != 0) {
            delete this;
        }
    }
}

void LIG::Reinit() {
    fn_8026B4FC((char*)this + 0xd8);
    fn_801210A4(this);
}

LIG* LIG::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    LIG* n = (LIG*)vf25(o, m);
    Duplicate__17K3D_LightInstanceFRC17K3D_LightInstance(n->kinst, kinst);
    fn_800B7A34(n);
    fn_8012107C(this, o, n, flags);
    return n;
}

// Clamp helpers: each field is compared against a constant in the order of the asm.
void LIG::CheckParamsOmniRT(K3D_tt_LightOmni_* p) {
    float* f = (float*)p;
    if (f[3] < 0.0f) f[3] = 0.0f;
    f[7] = 3.0f * f[3];
}

void LIG::CheckParamsDirectAttenuate(K3D_tt_LightDirectAttenuate_* p) {
    float* f = (float*)p;
    if (f[3] > f[7]) f[3] = f[7];
}

void LIG::CheckParamsMultiDirectAttenuate(K3D_tt_LightMultiDirectAttenuate* p) {
    float* f = (float*)p;
    if (f[3] > f[7]) f[3] = f[7];
}

// Spot light: f[3] <= f[7] (range), f[8] / f[9] (the two cone angles, radians) clamped to [0.01, 1.5607964].
void LIG::CheckParamsSpot(K3D_tt_LightSpot_* p) {
    float* f = (float*)p;
    if (f[3] > f[7]) f[3] = f[7];
    if (f[8] > f[9]) f[8] = f[9];
    if (f[8] < 0.01f) f[8] = 0.01f;
    if (f[8] > 1.5607964f) f[8] = 1.5607964f;
    if (f[9] < 0.01f) f[9] = 0.01f;
    if (f[9] > 1.5607964f) f[9] = 1.5607964f;
}

void LIG::CheckParamsBoxDir(K3D_tt_LightBoxDir_* p) {
    float* f = (float*)p;
    if (f[0] > f[3]) f[0] = f[3];
    if (f[1] > f[4]) f[1] = f[4];
    if (f[2] > f[5]) f[2] = f[5];
}

void LIG::CheckParamsBoxEnv(K3D_tt_LightBoxEnv_* p) {
    float* f = (float*)p;
    if (f[0] > f[3]) f[0] = f[3];
    if (f[1] > f[4]) f[1] = f[4];
    if (f[2] > f[5]) f[2] = f[5];
    if (f[14] < 1.0f) f[14] = 1.0f;
    if (f[6] < 0.0f) f[6] = 0.0f;
    if (f[6] > 0.95f) f[6] = 0.95f;
    if (f[7] < 0.0f) f[7] = 0.0f;
    if (f[7] > 4.0f) f[7] = 4.0f;
    if (f[8] < -1.0f) f[8] = -1.0f;
    if (f[8] > 3.0f) f[8] = 3.0f;
    if (f[9] < 0.05f) f[9] = 0.05f;
    if (f[9] > 0.95f) f[9] = 0.95f;
    if (f[10] < -1.0f) f[10] = -1.0f;
    if (f[10] > 3.0f) f[10] = 3.0f;
}

void LIG::CheckParamsSphereEnv(K3D_tt_LightSphereEnv_* p) {
    float* f = (float*)p;
    if (f[3] > f[7]) f[3] = f[7];
    if (f[16] < 1.0f) f[16] = 1.0f;
    if (f[8] < 0.0f) f[8] = 0.0f;
    if (f[8] > 0.95f) f[8] = 0.95f;
    if (f[9] < 0.0f) f[9] = 0.0f;
    if (f[9] > 4.0f) f[9] = 4.0f;
    if (f[10] < -1.0f) f[10] = -1.0f;
    if (f[10] > 3.0f) f[10] = 3.0f;
    if (f[11] < 0.05f) f[11] = 0.05f;
    if (f[11] > 0.95f) f[11] = 0.95f;
    if (f[12] < -1.0f) f[12] = -1.0f;
    if (f[12] > 3.0f) f[12] = 3.0f;
}
