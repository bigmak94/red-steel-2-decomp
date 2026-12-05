// Engine: TRG (trail) class core: IFV dispatchers, ctor/dtor, instance creation, Destroy/Reinit/Duplicate,
// type switching, the load callback, and the Rectangles_* helpers.
// Mode (the DumObj state at TRG+0x23C): 1 Rectangles, 2 Skidmarks, 3 Profiler, 4 XMen.
// Vtable: slot 0 (offset 0x08) = virtual deleting dtor, slot 25 (offset 0x6C) = po_GetNewInstance.
#include "LyN/lyn.h"

struct LOA_tt_Ref;
struct MTH_tt_Box;

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];                 // heap descriptor table
extern void* lbl_8054DD80;                       // loader context
extern void* lbl_8054E090;                       // K3D engine (scene at +0x10)
extern void* lbl_8054E178;                       // K3D render root

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_801109FC(void* obj, long, long);
extern "C" long fn_801216E8(void* node, long h, void* cur);
extern "C" void fn_801217E8(void* o, void* cur);
extern "C" void fn_8022B144(void* a, void* b, long c);
extern "C" long fn_8003101C(void* loader, void* src, long* out, long x, long y, long z);
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);
extern "C" unsigned short fn_8002CC1C(char** s, long kind, long a);
extern "C" unsigned char fn_8002C964(char** s, long kind, long a);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* ctx, unsigned long flags);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80130D2C(struct TRG* t);
extern "C" void fn_80130DB4(struct TRG* t);
extern "C" void fn_80130E90(struct TRG* t);
extern "C" void fn_8012E358(struct TRG* t);
extern "C" long fn_8012E4BC();
extern "C" void p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref();
void MTH_SetDefaultBox(MTH_tt_Box* b);
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* b, unsigned char* buf);

// K3D_TRG subobject at TRG+0x20 and the K3D_tt_DumObj_ at TRG+0x228: C++ names called as plain symbols.
extern "C" void __ct__7K3D_TRGFv(void* self);
extern "C" void InitVisualInstance__7K3D_TRGFv(void* self);
extern "C" void ReInit__7K3D_TRGFv(void* self);
extern "C" void ReleaseContent__7K3D_TRGFv(void* self);
extern "C" void Duplicate__7K3D_TRGFP7K3D_TRG(void* self, void* other);
extern "C" void DO_NeedGeom__3K3DFP14K3D_tt_DumObj_UlUlUl(void* k3d, void* d, unsigned long a, unsigned long b, unsigned long c);
extern "C" void DO_Destroy__3K3DFP14K3D_tt_DumObj_Ul(void* k3d, void* d, unsigned long a);
extern "C" void RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(void* scene, void* inst, const unsigned short* ids, unsigned short count);

// K3D_TRG subobject: only its destructor is declared so ~TRG() gets the compiler-generated member
// destruction (no vptr reset in the target, which a hand-written body call would add).
struct K3D_TRG { char data[0x200]; ~K3D_TRG(); };

struct OBJ_ { unsigned long w00; char pad04[0x14]; unsigned long flags18; };   // OBJ+0x18 flags

// Rectangles data block (TRG+0x244 in mode 1, 0x64 bytes).
struct TRG_Rect_ {
    unsigned char b00;              // 0x00
    char pad01[3];
    float f04, f08;                 // 0x04, 0x08
    unsigned long a0c, a10, a14;    // 0x0C, 0x10, 0x14
    long a18;                       // 0x18 (init -1)
    unsigned long a1c;              // 0x1C
    char pad20[4];
    long a24;                       // 0x24 (init -1)
    MTH_tt_Vector3 v28;             // 0x28
    MTH_tt_Vector3 v34;             // 0x34
    MTH_tt_Vector3 v40;             // 0x40
    char pad4c[4];
    float f50;                      // 0x50 (60)
    float f54;                      // 0x54 (0.5)
    long a58;                       // 0x58 (init -1)
    void* p5c;                      // 0x5C
    unsigned long a60;              // 0x60
};

// Table at TRG+0x12C (count at +2, items at +4); each item has a flag word at +0x18.
struct LOA_Tab_ { unsigned short pad0; unsigned short count; char** items; };

struct TRG {
    virtual ~TRG();                                  // slot 0 (0x08)
    virtual void vfill01() = 0; virtual void vfill02() = 0; virtual void vfill03() = 0;
    virtual void vfill04() = 0; virtual void vfill05() = 0; virtual void vfill06() = 0;
    virtual void vfill07() = 0; virtual void vfill08() = 0; virtual void vfill09() = 0;
    virtual void vfill10() = 0; virtual void vfill11() = 0; virtual void vfill12() = 0;
    virtual void vfill13() = 0; virtual void vfill14() = 0; virtual void vfill15() = 0;
    virtual void vfill16() = 0; virtual void vfill17() = 0; virtual void vfill18() = 0;
    virtual void vfill19() = 0; virtual void vfill20() = 0; virtual void vfill21() = 0;
    virtual void vfill22() = 0; virtual void vfill23() = 0; virtual void vfill24() = 0;
    virtual TRG* po_GetNewInstance(OBJ* o, MDF* m); // slot 25 (0x6C)

    char pad04[0x06];
    unsigned short s0a;             // 0x0A (init 0x27)
    char pad0c[0x0C];
    OBJ* obj;                       // 0x18
    char pad1c[0x04];
    K3D_TRG k3d;                    // 0x20: K3D_TRG subobject (also 0x124..0x220 fields live inside it)
    void* p220;                     // 0x220
    unsigned long a224;             // 0x224
    char pad228[0x10];              // 0x228: K3D_tt_DumObj_ (geometry at 0x238, state at 0x23C)
    void* geom238;                  // 0x238
    unsigned long mode;             // 0x23C
    unsigned short f240;            // 0x240
    char pad242[2];
    void* skid;                     // 0x244

    static TRG* spo_GetNewTRGInstance(OBJ* o, MDF* m);
    static void* p_Callback_LoadTRG(LOA_tt_Ref* ref);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    void IFVSetv(long id, MTH_tt_Vector3* v);
    void* IFVGetv(long id);
    void IFVSeti(long id, long v);
    long IFVGeti(long id);
    void IFVSetf(long id, float v);
    float IFVGetf(long id);

    void Destroy(unsigned long a, unsigned long b);
    void SetTRGType(unsigned long t);
    void* po_GetMaterial(unsigned long n);
    long Load(OBJ* o, unsigned long n, void** ptr);
    void Reinit();
    void AfterLoading();
    TRG* po_Duplicate(OBJ* o, unsigned long a, MDF* m);

    void Rectangles_Destroy();
    void Rectangles_Reinit();
    void Rectangles_SetDefault();
    void Rectangles_Duplicate(TRG* other);
    unsigned long* Rectangles_LoadFromBuffer(unsigned long* buf, unsigned long count);
    void Rectangles_IFVSetv(long id, MTH_tt_Vector3* v);
    void* Rectangles_IFVGetv(long id);
    void Rectangles_IFVSeti(long id, long v);
    long Rectangles_IFVGeti(long id);
    void Rectangles_IFVSetf(long id, float v);
    float Rectangles_IFVGetf(long id);
    void Skidmarks_IFVSetv(long id, MTH_tt_Vector3* v);
    void* Skidmarks_IFVGetv(long id);
    void Skidmarks_IFVSeti(long id, long v);
    long Skidmarks_IFVGeti(long id);
    void Skidmarks_IFVSetf(long id, float v);
    float Skidmarks_IFVGetf(long id);
    void Skidmarks_Duplicate(TRG* other);
    unsigned long* Skidmarks_LoadFromBuffer(unsigned long* buf, unsigned long count);
    void Profiler_IFVSetv(long id, MTH_tt_Vector3* v);
    void Profiler_IFVSeti(long id, long v);
    void Profiler_IFVSetf(long id, float v);
    void Profiler_Destroy();
    void Profiler_Reinit();
    void Profiler_SetDefault();
    void Profiler_Duplicate(TRG* other);
    unsigned long* Profiler_LoadFromBuffer(unsigned long* buf, unsigned long count);
    void XMen_Destroy();
    void XMen_Reinit();
    void XMen_SetDefault();
    void XMen_Duplicate(TRG* other);
    unsigned long* XMen_LoadFromBuffer(unsigned long* buf, unsigned long count);
    void XMen_IFVSeti(long id, long v);
    long XMen_IFVGeti(long id);
};

// ---- IFV dispatchers (tail calls to the per-mode implementations) ----

void TRG::IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (mode) {
    case 1: Rectangles_IFVSetv(id, v); break;
    case 2: Skidmarks_IFVSetv(id, v); break;
    case 3: Profiler_IFVSetv(id, v); break;
    }
}

void* TRG::IFVGetv(long id) {
    switch (mode) {
    case 1: return Rectangles_IFVGetv(id);
    case 2: return Skidmarks_IFVGetv(id);
    }
    return 0;
}

void TRG::IFVSeti(long id, long v) {
    switch (id) {
    case 2: f240 = (unsigned short)v; return;
    case 3: AT(unsigned char, this, 0x139) = (unsigned char)v; return;
    }
    switch (mode) {
    case 1: Rectangles_IFVSeti(id, v); break;
    case 2: Skidmarks_IFVSeti(id, v); break;
    case 3: Profiler_IFVSeti(id, v); break;
    case 4: XMen_IFVSeti(id, v); break;
    }
}

long TRG::IFVGeti(long id) {
    switch (id) {
    case 2: return f240;
    case 3: return AT(unsigned char, this, 0x139);
    }
    switch (mode) {
    case 1: return Rectangles_IFVGeti(id);
    case 2: return Skidmarks_IFVGeti(id);
    case 4: return XMen_IFVGeti(id);
    }
    return 0;
}

void TRG::IFVSetf(long id, float v) {
    switch (mode) {
    case 1: Rectangles_IFVSetf(id, v); break;
    case 2: Skidmarks_IFVSetf(id, v); break;
    case 3: Profiler_IFVSetf(id, v); break;
    }
}

float TRG::IFVGetf(long id) {
    switch (mode) {
    case 1: return Rectangles_IFVGetf(id);
    case 2: return Skidmarks_IFVGetf(id);
    }
    return 0.0f;
}

// ---- construction / destruction ----

// Constructor, written as a free function: a TRG::TRG() member would clash with the __ct__3TRGFv symbol
// that spo_GetNewTRGInstance calls. Order as the target: base ctor, vptr store, K3D part, field init.
extern char lbl_8044D6C8[];                      // TRG vtable
extern "C" void* __ct__3TRGFv(void* p) {
    TRG* self = (TRG*)p;
    fn_80120F20(self);
    *(void**)self = (void*)lbl_8044D6C8;
    __ct__7K3D_TRGFv(&self->k3d);
    AT(unsigned short, self, 0x0A) = 0x27;
    memset((char*)self + 0x228, 0, 0x14);
    MTH_SetDefaultBox((MTH_tt_Box*)((char*)self + 0x44));
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x19E58) != 0) InitVisualInstance__7K3D_TRGFv(&self->k3d);
    self->mode = 0;
    self->f240 = 0;
    self->skid = 0;
    return self;
}

// Allocates (when m is null) and constructs a TRG, stores its owner object, and sets up the visual instance.
TRG* TRG::spo_GetNewTRGInstance(OBJ* o, MDF* m) {
    TRG* t;
    if (m != 0) {
        t = (TRG*)m;
    } else {
        t = (TRG*)fn_8001CBD8(lbl_804A807C, 0x248);
        if (t != 0) t = (TRG*)__ct__3TRGFv(t);
    }
    t->obj = o;
    InitVisualInstance__7K3D_TRGFv(&t->k3d);
    return t;
}

TRG* TRG::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewTRGInstance(o, m);
}

void TRG::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(
            *(void**)((char*)lbl_8054E090 + 0x10), (char*)this + 0x6C, 0, 0);
        fn_80120F5C(this, a, b);
        DO_Destroy__3K3DFP14K3D_tt_DumObj_Ul(lbl_8054E178, (char*)this + 0x228, 1);
        switch (mode) {
        case 1: Rectangles_Destroy(); break;
        case 2: fn_80130D2C(this); break;
        case 3: Profiler_Destroy(); break;
        case 4: XMen_Destroy(); break;
        }
        ReleaseContent__7K3D_TRGFv(&k3d);
        if (a != 0) delete this;
    }
}

// Empty body: the K3D_TRG member dtor is compiler-generated (called with -1), and CodeWarrior then omits the vptr reset.
TRG::~TRG() {
}

// ---- duplication / reinit ----

TRG* TRG::po_Duplicate(OBJ* o, unsigned long a, MDF* m) {
    TRG* t = this->po_GetNewInstance(o, m);
    fn_8012107C(this, o, t, a);
    t->SetTRGType(mode);
    t->f240 = f240;
    switch (mode) {
    case 1:
        memcpy(t->skid, skid, 0x64);
        t->Rectangles_Duplicate(this);
        break;
    case 2:
        memcpy(t->skid, skid, 0x9C);
        t->Skidmarks_Duplicate(this);
        break;
    case 3:
        memcpy(t->skid, skid, 0x144);
        t->Profiler_Duplicate(this);
        break;
    case 4:
        t->XMen_Duplicate(this);
        break;
    }
    Duplicate__7K3D_TRGFP7K3D_TRG(&k3d, &t->k3d);
    return t;
}

void TRG::Reinit() {
    fn_801210A4(this);
    switch (mode) {
    case 1: Rectangles_Reinit(); break;
    case 2: fn_80130DB4(this); break;
    case 3: Profiler_Reinit(); break;
    case 4: XMen_Reinit(); break;
    }
    if (a224 != 0) {
        AT(void*, this, 0x124) = (char*)this + 0x20;
        OBJ_* o = (OBJ_*)obj;
        if (o->flags18 & 0x08000000) fn_801109FC(obj, 1, 1);
        AT(unsigned long, this, 0x1F8) = o->w00;
        AT(unsigned long, this, 0x218) = mode;
        AT(unsigned short, this, 0x214) = f240;
    } else {
        DO_NeedGeom__3K3DFP14K3D_tt_DumObj_UlUlUl(lbl_8054E178, (char*)this + 0x228, 0, 0, 0);
        AT(void*, this, 0x124) = geom238;
    }
    ReInit__7K3D_TRGFv(&k3d);
    if (a224 != 0) {
        char* tab = (char*)AT(void*, this, 0x12C);
        if (tab != 0) {
            unsigned long idx = f240;
            unsigned short cnt = AT(unsigned short, tab, 2);
            char* item;
            if (idx >= cnt) item = ((char**)AT(void*, tab, 4))[cnt - 1];
            else item = ((char**)AT(void*, tab, 4))[idx];
            if (item != 0) AT(unsigned long, this, 0x7C) = AT(unsigned long, item, 0x18);
        }
    }
}

void TRG::SetTRGType(unsigned long t) {
    switch (mode) {
    case 1: Rectangles_Destroy(); break;
    case 2: fn_80130D2C(this); break;
    case 3: Profiler_Destroy(); break;
    case 4: XMen_Destroy(); break;
    }
    mode = t;
    switch (t) {
    case 1:
        skid = fn_8001CBD8(lbl_804A807C, 0x64);
        memset(skid, 0, 0x64);
        Rectangles_SetDefault();
        break;
    case 2:
        skid = fn_8001CBD8(lbl_804A807C, 0x9C);
        memset(skid, 0, 0x9C);
        fn_80130E90(this);
        break;
    case 3:
        skid = fn_8001CBD8(lbl_804A807C, 0x144);
        memset(skid, 0, 0x144);
        Profiler_SetDefault();
        break;
    case 4:
        skid = fn_8001CBD8(lbl_804A807C, 0xC44);
        memset(skid, 0, 0xC44);
        XMen_SetDefault();
        break;
    }
}

void* TRG::po_GetMaterial(unsigned long n) {
    if (n != 0) return 0;
    return AT(void*, this, 0x12C);
}

extern "C" long fn_8012E4BC() {
    return 0xA0;
}

// ---- load path ----

void* TRG::p_Callback_LoadTRG(LOA_tt_Ref* ref) {
    char* cur;
    long out;
    cur = (char*)fn_8003101C(lbl_8054DD80, ref, &out, 0, 0, -1);
    if (cur == 0) return 0;
    TRG* t = spo_GetNewTRGInstance(*(OBJ**)((char*)ref + 8), 0);
    cur = (char*)fn_801216E8(t, (long)cur, *(void**)((char*)ref + 4));
    if (cur == 0) {
        delete t;
        return 0;
    }
    unsigned long ty = fn_8002CCDC(&cur, 2, 0, 0);
    if (AT(unsigned short, t, 0x8) < 3) ty = ty + 1;
    t->SetTRGType(ty);
    if (AT(unsigned short, t, 0x8) > 1) {
        AT(unsigned short, t, 0x240) = fn_8002CC1C(&cur, 2, 0);
        AT(unsigned char, t, 0x139) = fn_8002C964(&cur, 2, 0);
    } else {
        AT(unsigned short, t, 0x240) = 0;
    }
    if (AT(unsigned short, t, 0x8) > 0xB) AT(unsigned char, t, 0x13E) = fn_8002C964(&cur, 2, 0);
    else AT(unsigned char, t, 0x13E) = 0;
    if (AT(unsigned short, t, 0x8) >= 7) AT(unsigned long, t, 0x80) = fn_8002CCDC(&cur, 2, 0, 0);
    switch (t->mode) {
    case 1: cur = (char*)t->Rectangles_LoadFromBuffer((unsigned long*)cur, AT(unsigned short, t, 0x8)); break;
    case 2: cur = (char*)t->Skidmarks_LoadFromBuffer((unsigned long*)cur, AT(unsigned short, t, 0x8)); break;
    case 3: cur = (char*)t->Profiler_LoadFromBuffer((unsigned long*)cur, AT(unsigned short, t, 0x8)); break;
    case 4: cur = (char*)t->XMen_LoadFromBuffer((unsigned long*)cur, AT(unsigned short, t, 0x8)); break;
    }
    cur = (char*)MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)((char*)t + 0x44), (unsigned char*)cur);
    unsigned long f = fn_8002CCDC(&cur, 2, 0, 0);
    if (f != 0) fn_800312A4(f, (char*)t + 0x12C, (void (*)())p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref, 0, 0);
    if (AT(unsigned short, t, 0x8) < 3) fn_8002CCDC(&cur, 2, 0, 0);
    fn_801217E8(t, *(void**)((char*)ref + 4));
    return t;
}

long TRG::Load(OBJ* o, unsigned long n, void** ptr) {
    fn_800312A4(n, ptr, (void (*)())p_Callback_LoadTRG, o, 0);
    return 1;
}

void TRG::AfterLoading() {
    void* p = AT(void*, this, 0x12C);
    if (p != 0) fn_8022B144(p, lbl_8054DD80, 0);
    fn_8012E358(this);
}

// Out of address order on purpose: AfterLoading calls it out of line, so it must not be inlined into it.
extern "C" void fn_8012E358(TRG* t) {
    InitVisualInstance__7K3D_TRGFv(&t->k3d);
}

// ---- Rectangles helpers ----

#define SK(t) ((TRG_Rect_*)AT(void*, (t), 0x244))

void TRG::Rectangles_Destroy() {
    if (skid != 0) {
        if (SK(this)->p5c != 0) {
            fn_800403C4(lbl_804A807C, SK(this)->p5c);
            SK(this)->p5c = 0;
        }
        fn_800403C4(lbl_804A807C, skid);
        skid = 0;
    }
}

void TRG::Rectangles_Reinit() {
    TRG_Rect_* r = (TRG_Rect_*)skid;
    AT(void*, this, 0x220) = r;
    r->a18 = -1;
    SK(this)->a10 = 0;
    SK(this)->a14 = 0;
    SK(this)->b00 = 0;
    SK(this)->a58 = -1;
}

void TRG::Rectangles_SetDefault() {
    TRG_Rect_* r = (TRG_Rect_*)skid;
    r->p5c = 0;
    SK(this)->f04 = 0.2f;
    SK(this)->f08 = 0.2f;
    SK(this)->f54 = 0.5f;
    SK(this)->f50 = 60.0f;
    SK(this)->a1c = 0;
    SK(this)->a0c = 0;
    SK(this)->a24 = -1;
    SK(this)->a58 = -1;
    SK(this)->a60 = 0;
    fn_80017540(&SK(this)->v40, 0.0f, 0.0f, 1.0f);
    fn_80017540(&SK(this)->v28, 0.0f, 0.0f, 0.0f);
    fn_80017540(&SK(this)->v34, 1.0f, 0.0f, 0.0f);
}
