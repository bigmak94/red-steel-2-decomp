// Script API: OBJ destroy / apply-rank / merge-modifier / bounding-box natives (0x8011B5DC-0x8011BE08).
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct MTH_tt_Box { char pad[0x28]; };
struct ViD_tt_EngCallback_;
struct K3D_BasicCamera;

struct OBJ {
    unsigned long f00;               // 0x00
    char pad0[0x04];
    OBJ* f08;                        // 0x08: object reference (fn_8011BD00 checks f08->f04)
    char pad1[0x08];
    unsigned long f14;               // 0x14: state flags (0x8 apply, 0x20 render, 0x400000 ...)
    unsigned long f18;               // 0x18: lifecycle flags (0x2 dying, 0x10000000 / 0x20000000 tests)
    char pad2[0x0c];
    unsigned char b28;               // 0x28: apply rank (fn_8011BAD8)
    unsigned char b29;               // 0x29: apply-always-able flag (fn_8011BC18)
    char pad3[0x4c];
    unsigned short f76;              // 0x76: halfword stored by fn_8011B614
    char pad4[0x14];
    void* f8c;                       // 0x8C: pointer tested by fn_8011B614
    void UpdateInheritApplyFlag();
    void UpdateInheritRenderFlag();
    void SetDying();
    void RecomputeAbleFlags();
    void MergeModifiers(OBJ* other, unsigned long mode);
    void DelMergeModifiers();
    void CallCallback(unsigned long id, void* data);
    void GetOOBox(MTH_tt_Box* box);
    static void ChangeApplyRank(ViD_tt_EngCallback_* cb, void* data);
};

struct ViD {
    char pad[0x85E4];
    unsigned long f85E4;             // universe+0x85E4: tested by fn_8011BD54
    void OBJScriptListSet(OBJ* obj, unsigned long v);
    unsigned long u32_SearchApplyAlwaysAbleObject(OBJ* obj, unsigned long v);
    void ResetApplyAlwaysAble(OBJ* obj, unsigned long v);
    void SetApplyAlwaysAble(OBJ* obj);
};

struct ViD_tt_EngCallback_ {
    void (*f00)(ViD_tt_EngCallback_*, void*);
    unsigned long f04;
    OBJ* f08;
    long f0c;
    unsigned long f10, f14, f18, f1c, f20;
};

struct MDF {
    char pad0[4];
    unsigned long f04;
    void FullUpdateGraphicInstances();
};

// virtual object at (ViD_go_Modifiers entry)+0x18: slot 0x74 = virtual index 27 (first virtual at +8)
struct ModHook_ {
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26();
    virtual MDF* vf27(OBJ* obj, long a, long b);
};

struct ENG_ { char pad[0x23804]; OBJ* f23804; OBJ* f23808; };
struct OBJRef_ { unsigned long f00; unsigned long f04; };
struct K3D_BasicCamera {
    char pad[0x8c];
    float f8c, f90, f94, f98;
    long BV3Dto2DRect_4IA(const MTH_tt_Box* box, const MTH_tt_TrMatrix* m, float a, float b, float c, float d,
                          MTH_tt_Vector3* v0, MTH_tt_Vector3* v1) const;
};

extern ViD* lbl_8054DD84;                    // universe
extern ENG_* lbl_8054DDF0;                   // engine state (current / pending object slots at +0x23804 / +0x23808)
extern char ViD_go_Modifiers[0x1C];
extern char lbl_804A807C[0x480];             // engine heap

extern "C" OBJ* fn_800817F0();               // pop OBJ*
extern "C" long fn_8011B59C(unsigned long x);
extern "C" long fn_8007E2C0();               // pop long
extern "C" void* fn_8007E2EC();
extern "C" OBJ* fn_80090490();               // pop OBJ* (second)
extern "C" void fn_8007E434(long v);         // push long
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long, long);
extern "C" void fn_80025230(void* p, OBJ** pobj);
extern "C" void** fn_80025A9C(void*, unsigned long, long);
extern "C" void fn_80076C38(void* universe, void* p, MDF* m);
extern "C" K3D_BasicCamera* fn_800829C0(void* universe, long id);
extern "C" void fn_80110254(OBJ* obj, void* ref);
extern "C" long fn_80112198(void** p, long x);
extern "C" void fn_8006C02C(void* universe);
extern "C" void fn_8006FC88(void* universe, void* cb);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" unsigned long* fn_802CC540(long);

// Script native: "is the object dying" -> a non-zero value when the dying flag (0x2) is set.
long OBJ_IsDying_C(OBJ* obj) { return (obj->f18 & 2) != 0; }

extern "C" void fn_8011B614(OBJ* obj, unsigned short flag) {
    OBJ* o = obj;
    if (o == 0) return;
    if (o->f18 & 2) return;
    if (o->f14 & 0x8) {
        o->f14 &= ~0x8ul;
        o->UpdateInheritApplyFlag();
    }
    if (o->f14 & 0x20) {
        o->f14 &= ~0x20ul;
        o->UpdateInheritRenderFlag();
    }
    lbl_8054DD84->OBJScriptListSet(o, 0);
    o->CallCallback(0xEFFFF, 0);
    if (!(o->f18 & 0x10000000)) return;
    if (o->f18 & 0x20000000) return;
    o->f76 = flag;
    o->SetDying();
    if (o->f8c != 0) return;
    fn_80025230((char*)lbl_8054DD84 + 0x40d0, &o);
}

extern "C" char* fn_8011B5DC(char* pc) {
    fn_8007E434(fn_8011B59C(fn_8007E2C0()));
    return pc + 4;
}

// NONMATCHING: 98.6% register allocation of the engine pointer (addis target register); logic verified
extern "C" char* fn_8011B720(char* pc) {
    OBJ* o = lbl_8054DDF0->f23804;
    lbl_8054DDF0->f23804 = lbl_8054DDF0->f23808;
    fn_8007E434(OBJ_IsDying_C(o));
    return pc + 4;
}

extern "C" char* fn_8011B774(char* pc) {
    fn_8011B614(fn_800817F0(), 1);
    return pc + 4;
}

void OBJ_Destroy_C(OBJ* obj) { fn_8011B614(obj, 1); }

unsigned long* OBJ_Destroy(unsigned long* pc) {
    OBJ* o = fn_800817F0();
    fn_8011B614(o, 1);
    if (o == lbl_8054DDF0->f23808) return (unsigned long*)3;
    return pc + 1;
}

extern "C" char* fn_8011B80C(char* pc) {
    OBJ* o = fn_800817F0();
    long x = fn_8007E2C0();
    fn_8011B614(o, (unsigned short)x);
    if (o == lbl_8054DDF0->f23808) return (char*)3;
    return pc + 4;
}

// NONMATCHING: 97.7% branch layout of the second ViD_go_Modifiers lookup (target places it out of line); logic verified
extern "C" MDF* fn_8011B870(OBJ* obj, long x) {
    void** r = fn_80025A9C(ViD_go_Modifiers, (unsigned short)x, 0);
    if (r != 0) {
    } else {
        r = fn_80025A9C(ViD_go_Modifiers, 0x11, 0);
    }
    ModHook_* h = (ModHook_*)r[6];
    MDF* m = h->vf27(obj, 1, 0);
    if (m == 0) return 0;
    m->f04 |= 0x100;
    fn_80076C38(lbl_8054DD84, (char*)obj + 0x2c, m);
    m->FullUpdateGraphicInstances();
    obj->RecomputeAbleFlags();
    return m;
}

extern "C" char* fn_8011B92C(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434((long)fn_8011B870(obj, fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8011B974(char* pc) {
    OBJ* obj = fn_800817F0();
    OBJ* other = fn_80090490();
    obj->MergeModifiers(other, 0);
    return pc + 4;
}

extern "C" char* fn_8011B9BC(char* pc) {
    OBJ* obj = fn_800817F0();
    OBJ* other = fn_80090490();
    obj->DelMergeModifiers();
    obj->MergeModifiers(other, 0);
    return pc + 4;
}

extern "C" char* fn_8011BA10(char* pc) {
    fn_800817F0()->DelMergeModifiers();
    return pc + 4;
}

extern "C" char* fn_8011BA44(char* pc) {
    fn_800817F0();
    long x = fn_8007E2C0();
    void* h = fn_8007E2EC();
    long r = fn_80112198(&h, x);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_8011BAA4(char* pc) {
    fn_800817F0();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 96.1% zero-store register (target keeps 0 in r6, plus one dead li r5,0); logic verified
extern "C" void fn_8011BAD8(OBJ* obj, long flag) {
    if (obj->b28 == (unsigned char)flag) return;
    unsigned long* cur = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx;
    if (cur) idx = cur[*(unsigned long*)(heap + 0x388)];
    else idx = 0;
    void* pool = *(void**)(heap + idx * 0x2C + 0x3C);
    ViD_tt_EngCallback_* cb = (ViD_tt_EngCallback_*)fn_800400DC(heap, 0x24, pool);
    cb->f20 = 0;
    cb->f00 = &OBJ::ChangeApplyRank;
    cb->f08 = obj;
    cb->f0c = flag;
    cb->f10 = 0;
    cb->f14 = 0;
    cb->f1c = 0;
    cb->f04 = 3;
    cb->f18 = 0;
    fn_8006FC88(lbl_8054DD84, cb);
}

extern "C" char* fn_8011BB9C(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8011BAD8(obj, fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_8011BBE0(char* pc) {
    fn_8007E434(fn_800817F0()->b28);
    return pc + 4;
}

extern "C" void fn_8011BC18(OBJ* obj, long flag) {
    unsigned char cur = obj->b29;
    if (cur != (unsigned char)flag) {
        unsigned long r = lbl_8054DD84->u32_SearchApplyAlwaysAbleObject(obj, cur);
        lbl_8054DD84->ResetApplyAlwaysAble(obj, r);
        obj->b29 = (unsigned char)flag;
        lbl_8054DD84->SetApplyAlwaysAble(obj);
    }
}

extern "C" char* fn_8011BC84(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8011BC18(obj, fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_8011BCC8(char* pc) {
    fn_8007E434(fn_800817F0()->b29);
    return pc + 4;
}

extern "C" void fn_8011BD00(OBJ* obj) {
    void* r = obj->f08;
    if (r == 0) return;
    if (((OBJRef_*)r)->f04 == 0) return;
    fn_80110254(obj, r);
}

extern "C" char* fn_8011BD20(char* pc) {
    fn_8011BD00(fn_800817F0());
    return pc + 4;
}

long OBJ_BVView3Dto2DRect_C(OBJ* obj, long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    K3D_BasicCamera* cam = fn_800829C0(lbl_8054DD84, id);
    if (lbl_8054DD84->f85E4 == 0) return 0;
    if (obj == 0) return 0;
    MTH_tt_Box box;
    obj->GetOOBox(&box);
    MTH_tt_TrMatrix* m = fn_8006D108(obj, 1, 1);
    return cam->BV3Dto2DRect_4IA(&box, m, cam->f8c, cam->f90, cam->f94, cam->f98, a, b);
}
