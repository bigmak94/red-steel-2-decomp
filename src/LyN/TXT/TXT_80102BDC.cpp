// Text sound lookup (TXT) natives and the vegetation object (VEG), packet D0189: TXT_SoundGet_C and its
// script natives, VEG constructor, instance factory, Destroy, duplication, reinit, visibility, load and
// the render-state update.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long key);
struct MTH_tt_TrMatrix;
extern "C" void* fn_800CC538(long size);         // VM pop of a size-byte block
extern "C" void fn_8007E434(long v);             // VM push long
extern "C" char* fn_8010128C(void* ev);
extern "C" void fn_80120F20(void* self);         // base constructor
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_801217E8(void* node, long n);
extern "C" unsigned long* fn_801216E8(void* node, unsigned long* cur, long n);
extern "C" void* fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* a, long b);
extern "C" void fn_801109FC(void* o, long a, long b);
extern "C" void* fn_80076DE4(void* universe, void* key, long kind);
extern "C" int fn_8006D598(const char* fmt, ...);
extern void* lbl_8054DD80;                       // loader
extern void* lbl_8054DD84;                       // universe

// VM stack used by the float natives
extern char* lbl_8054DE18;                       // float buffer base
extern long lbl_8054DE20;                        // float buffer offset (bytes)
extern char** lbl_8054DE1C;                      // pointer table
extern long lbl_8054DE24;                        // pointer table count

unsigned long* LOA_pt_KeySearchAddress(unsigned long key, unsigned long zero);
struct TXT_tt_TextLang_;
struct TXT_tt_TextEval_ { unsigned long id; unsigned long key; };   // +0 id, +4 key for LOA search
struct TXT_tt_TextIDSpec_ { char pad0[8]; unsigned long* p8; };      // +8 -> sound value
class TXT {
public:
    static TXT_tt_TextIDSpec_* pt_IDToTextIDSpec(unsigned long id, TXT_tt_TextLang_* lang);
};

// ---- text sound and script natives ----

// NONMATCHING: 97% the second read of spec->p8 for the return is CSE-d into the flag path (target reloads it)
unsigned long TXT_SoundGet_C(TXT_tt_TextEval_* ev) {
    unsigned long* key = LOA_pt_KeySearchAddress(ev->key, 0);
    if (key == 0) return 0;
    TXT_tt_TextIDSpec_* spec = TXT::pt_IDToTextIDSpec(ev->id, (TXT_tt_TextLang_*)*key);
    if (spec != 0) {
        int ok = 0;
        unsigned long* p = spec->p8;
        if (p != 0 && (unsigned long)p != 0xFFFFFFFF) ok = 1;
        if (ok) return *spec->p8;
    }
    return 0;
}

extern "C" char* fn_80102C70(char* pc) {
    fn_8007E434((long)TXT_SoundGet_C((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}

extern "C" float fn_80102CAC(TXT_tt_TextEval_* ev) {
    LOA_pt_KeySearchAddress(ev->key, 0);
    char* p = fn_8010128C(ev);
    if (p != 0) return *(float*)(p + 0x14);
    return 0.0f;
}

// NONMATCHING: 91% register allocation and load order of the float/pointer stack update (logic verified)
extern "C" char* fn_80102CFC(char* pc) {
    float f = fn_80102CAC((TXT_tt_TextEval_*)fn_800CC538(8));
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = f;
    long n = lbl_8054DE24;
    char* base = lbl_8054DE18;
    long off = lbl_8054DE20;
    long m = n + 1;
    lbl_8054DE1C[n] = base + off;
    lbl_8054DE24 = m;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return pc + 4;
}

extern "C" long fn_80102D70() { return 0x10; }

// ---- VEG (vegetation object) ----

struct VEG_Owner_ {                    // VEG+0x18: owner (OBJ) fields read by the VEG code
    MTH_tt_TrMatrix* matrix;           // 0x00
    char pad04[0x14];                  // 0x04..0x17
    unsigned long flags18;             // 0x18 (0x800 visible, 0x08000000 refresh matrix)
    char pad1c[0x10];                  // 0x1C..0x2B
    char key2c[4];                     // 0x2C (key for fn_80076DE4)
    char pad30[0x34];                  // 0x30..0x63
    char ids64[0x10];                  // 0x64 (visibility id list)
    unsigned char count74;             // 0x74
};

class K3D_GraphicInstance;
class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;

class K3D_GraphicInstance {
public:
    void SetMatrix(const MTH_tt_TrMatrix& m);
};

class K3D_veg {                        // VEG+0x20 (0x2C bytes)
public:
    K3D_veg();
    virtual ~K3D_veg();
    virtual void vf1(void* inst);      // slot 1 (+0x0C)
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();                // slot 7 (+0x24)
    virtual void vf8();
    virtual void vf9();
    virtual void vf10(void* loader);   // slot 10 (+0x30)
    virtual void vf11();
    virtual void vf12();               // slot 12 (+0x38)
    virtual void vf13(unsigned long);  // slot 13 (+0x3C)
    void InitVisualInstance();
    void Duplicate(K3D_veg* dst);
    unsigned long* LoadVegFromBuffer(unsigned long* cur, unsigned long n);
    char pad[0x28];
};

class K3D_VisRef {                     // VEG+0x25C object (flags word at +0x20)
public:
    virtual void vf0();
    virtual void vf1();
    virtual K3D_VisRef* vf2(long a);
    char pad[0x1c];
    unsigned long flags20;
};

struct LOA_tt_Ref { char pad0[4]; long f4; class VEG* f8; };
struct MTH_tt_TrMatrix;

extern "C" void* __ct__3VEGFv(void* self);

struct VEG_Base_ { VEG_Base_() { fn_80120F20(this); } };

class VEG : public VEG_Base_ {
public:
    VEG();
    virtual ~VEG();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(void* a, void* b);

    VEG* spo_GetNewVEGInstance(OBJ* obj, MDF* mdf);
    VEG* po_GetNewInstance(OBJ* a, MDF* b);
    VEG* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);
    void Reinit();
    void OnChangeVisGizmo();
    void CleanGeometricData();
    void CleanIfOld(unsigned long a);
    void* po_GetMaterial(unsigned long n);
    static VEG* p_Callback_LoadVEG(LOA_tt_Ref* ref);
    long Load(OBJ* obj, unsigned long id, void** slot);
    void AfterLoading();
    void UpdateRenderState(unsigned char unused);
    void UpdateDisplayMatrix();

    unsigned long flags4;              // 0x04 (bits 0x8 and 0x40 read by UpdateRenderState)
    unsigned short ver8;               // 0x08 (version, must be >= 0xF to load the new format)
    unsigned short u0a;                // 0x0A (0x21 after the constructor)
    char pad0c[0xc];                   // 0x0C..0x17
    VEG_Owner_* desc;                  // 0x18 (owner, set by spo_GetNewVEGInstance)
    char pad1c[4];                     // 0x1C..0x1F
    K3D_veg sub20;                     // 0x20..0x4B (K3D vegetation object)
    char pad4c[0xc0];                  // 0x4C..0x10B (K3D graphic instance at +0x4C)
    void* p10c;                        // 0x10C (material)
    char pad110[0x14c];                // 0x110..0x25B
    K3D_VisRef* p25c;                  // 0x25C
    void* p260;                        // 0x260 (visual, set by OnChangeVisGizmo)
    unsigned long h264;                // 0x264 (handle, 0xFFFFFFFF = none)
    char pad268[0x88];                 // 0x268..0x2EF (object size 0x2F0)
};

VEG::VEG() {
    u0a = 0x21;
}

VEG* VEG::spo_GetNewVEGInstance(OBJ* obj, MDF* mdf) {
    VEG* inst;
    if (obj != 0) {
        inst = (VEG*)obj;
    } else {
        unsigned long* t = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long k = (t != 0) ? t[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + k * 0x2c + 0x3c);
        inst = (VEG*)fn_800400DC(heap, 0x2f0, user);
        if (inst != 0) inst = (VEG*)__ct__3VEGFv(inst);
    }
    inst->desc = (VEG_Owner_*)this;
    inst->sub20.InitVisualInstance();
    return inst;
}

VEG* VEG::po_GetNewInstance(OBJ* a, MDF* b) {
    return ((VEG*)a)->spo_GetNewVEGInstance((OBJ*)b, b);
}

extern "C" void fn_80102E70(VEG* self, unsigned long a, unsigned long b) {
    if (b != 0) return;
    fn_80120F5C(self, a, b);
    lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)self + 0x4c), 0, 0);
    K3D_veg* s = &self->sub20;
    s->vf7();
    if (a != 0) delete self;
}

VEG::~VEG() {
}

VEG* VEG::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    VEG* dst = (VEG*)vf25(o, m);
    fn_8012107C(this, o, dst, flags);
    sub20.Duplicate(&dst->sub20);
    return dst;
}

void VEG::Reinit() {
    K3D_veg* s = &sub20;
    s->vf1((char*)this + 0x4c);
    p260 = 0;
    fn_801210A4(this);
}

// NONMATCHING: 99% h264 is loaded into a different register (r4 vs r6)
void VEG::OnChangeVisGizmo() {
    if (h264 != 0xFFFFFFFF && desc != 0) {
        void* r = fn_80076DE4(lbl_8054DD84, desc->key2c, 3);
        if (r != 0) p260 = (char*)r + 0x20;
    }
}

void VEG::CleanGeometricData() {
    K3D_veg* s = &sub20;
    s->vf12();
}

void VEG::CleanIfOld(unsigned long a) {
    K3D_veg* s = &sub20;
    s->vf13(a);
}

void* VEG::po_GetMaterial(unsigned long n) {
    if (n != 0) return 0;
    return p10c;
}

extern "C" unsigned long fn_801030BC() { return 0x20; }

// NONMATCHING: 98% the spo call does not emit the li r5,0 mdf argument of the target
VEG* VEG::p_Callback_LoadVEG(LOA_tt_Ref* ref) {
    unsigned long size;
    VEG* self;
    unsigned long* cur = (unsigned long*)fn_8003101C(lbl_8054DD80, ref, &size, 0, 0, -1);
    if (cur == 0) return 0;
    self = ref->f8->spo_GetNewVEGInstance(0, 0);
    cur = fn_801216E8(self, cur, ref->f4);
    if (cur == 0) {
        delete self;
        return 0;
    }
    if (self->ver8 < 0xf) {
        fn_801217E8(self, ref->f4);
        fn_8006D598("[VEG]WAR6100: Can't load VEG $k%x. Version is too old\n");
        return self;
    }
    K3D_veg* s = &self->sub20;
    s->LoadVegFromBuffer(cur, self->ver8);
    fn_801217E8(self, ref->f4);
    return self;
}

long VEG::Load(OBJ* obj, unsigned long id, void** slot) {
    fn_800312A4(id, slot, (void (*)())&VEG::p_Callback_LoadVEG, obj, 0);
    return 1;
}

void VEG::AfterLoading() {
    OnChangeVisGizmo();
    K3D_veg* s = &sub20;
    s->vf10(lbl_8054DD80);
    if (p25c != 0) {
        if (p25c->vf2(0) != 0) {
            p25c->vf2(0)->flags20 |= 0x20;
        }
    }
}

// NONMATCHING: 96% branch layout of the visibility flag (target branches on flags & 0x40 with bne)
void VEG::UpdateRenderState(unsigned char unused) {
    int vis = 0;
    if (flags4 & 8) {
        int c = 0;
        if (flags4 & 0x40) {
            c = 1;
        } else {
            if (desc->flags18 & 0x800) c = 1;
        }
        if (c) vis = 1;
    }
    vf21();
    if (vis) {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)this + 0x4c),
                                                        (const unsigned short*)desc->ids64,
                                                        (unsigned short)desc->count74);
    } else {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)this + 0x4c), 0, 0);
    }
}

void VEG::UpdateDisplayMatrix() {
    VEG_Owner_* d = desc;
    if (d->flags18 & 0x08000000) fn_801109FC(d, 1, 1);
    K3D_GraphicInstance* inst = (K3D_GraphicInstance*)((char*)this + 0x4c);
    inst->SetMatrix(*d->matrix);
}
