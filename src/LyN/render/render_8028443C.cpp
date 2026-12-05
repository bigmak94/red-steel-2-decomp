// K3D render lists and viewpoint helpers (render 8028443C-802863F8, packet D0157): K3D_RenderList_Shadow dtor,
// K3D_RL_PoolOldGen Clear / PostProcess, K3D_SymmetryData::Process, the viewpoint block at K3D+0x1AAB8 (nesting
// counter), the K3D_tt_RenderParams default setup fn_80285840, RenderViewport / RenderViewpoint, the VP_* view-point
// parameter setters and getters, and the BVO background-video setters.
// lbl_8054E178 = K3D render root (virtual slot 47 = 0xC4), lbl_8054E090 = K3D_VisibilityManager,
// lbl_804A807C = K3D heap.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct K3D_texpro_video;
struct K3D_GraphicInstance;
struct K3D_VisualInstance;
struct K3D_RenderList;
struct K3D_tt_ViewPoint { unsigned long f00; unsigned long mode; char p08[0x110]; };   // 0x118 bytes, mode at +4

template <class T, class U, int N> class TOOvector {
public:
    void x_Add(T const& v);
};

// Element objects: vtable slot 0x10 is virtual index 2 (first virtual at +8).
struct K3D_RL_VObjA { virtual void f0(); virtual void f1(); virtual void f2(); };
struct K3D_RL_VObjB { virtual void f0(); virtual void f1(); virtual void f2(); };

// K3D render root: only the virtual slots this packet calls are declared (slot 47 at vtable offset 0xC4).
class K3D {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(bool b); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47();
    void RenderViewpoint(bool b);
    void Render2D();
    void VP_SetViewPoints(K3D_tt_ViewPoint* vp);
    void VP_SetParam(unsigned long kind, unsigned long v, unsigned long idx);
    unsigned long VP_u32_GetParam(unsigned long kind, unsigned long idx);
    void BVO_SetBgVideO(K3D_texpro_video* v);
    void BVO_SetViewports(unsigned char v);
    void BVO_SetPlayOnBackground(unsigned long v);
};


extern K3D* lbl_8054E178;                  // K3D render root

extern char lbl_804A807C[];                  // K3D heap
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80216AAC(void* p, long mode);
class K3D_SymmetryData;
extern "C" K3D_GraphicInstance* fn_80264B04(K3D_SymmetryData* self, K3D_VisualInstance* vi);
extern "C" void fn_80285C44(K3D* self, bool b);
extern "C" void fn_8027CC88(long v);
struct K3D_RenderListPool;
class K3D_VisibilityManager {
public:
    void ComputeVisibility(K3D_RenderListPool* pool);
};
extern K3D_VisibilityManager* lbl_8054E090;  // K3D visibility manager
// Sub-objects of the viewpoint block: slot 3 (0x14), slot 5 (0x1C, one pointer argument), slot 7 (0x24).
struct K3D_RL_VIface {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(void* p); virtual void f6(); virtual void f7();
};
extern "C" void fn_8028595C(K3D* self);
extern "C" void fn_80207A84(void* obj, long v);
extern "C" void fn_80217D04(void* obj, void* p, long flag);
extern "C" unsigned long fn_802825D4(K3D* self);

extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// K3D_RenderList base (dtor defined elsewhere) and the shadow list that adds the K3D heap operator delete.
class K3D_RenderList {
public:
    virtual ~K3D_RenderList();
};

class K3D_RenderList_Shadow : public K3D_RenderList {
public:
    virtual ~K3D_RenderList_Shadow();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

K3D_RenderList_Shadow::~K3D_RenderList_Shadow() {}

// K3D_RL_PoolOldGen: inline arrays of 0x394-byte elements (+0x8, +0x3A0, +0x3DC, +0x3F4), 0x14-byte slots
// (+0x3B8, +0x3BC, +0x3C0, +0x3C4), singles at +0xC, +0x10, +0x3A4, +0x3A8, ... and the count byte at +0x434.
class K3D_RL_PoolOldGen {
public:
    void Clear();
    void PostProcess();
};

// NONMATCHING: 98% register allocation of the loop (logic verified)
void K3D_RL_PoolOldGen::Clear() {
    unsigned long i = 0;
    unsigned long offS = 0;
    unsigned long offA = 0;
    for (; i < FLD(unsigned char, this, 0x434); i++) {
        fn_80216AAC((char*)FLD(char*, this, 0x8) + offA + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3A0) + offA + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3DC) + offA + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3C4) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3BC) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3C0) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3B8) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3F4) + offA + 4, 0);
        offA += 0x394;
        offS += 0x14;
    }
    fn_80216AAC((char*)this + 0x10, 0);
    fn_80216AAC((char*)this + 0x3A8, 0);
    fn_80216AAC((char*)this + 0x3CC, 0);
    fn_80216AAC((char*)this + 0x3E4, 0);
    fn_80216AAC((char*)this + 0x3FC, 0);
    fn_80216AAC((char*)this + 0x410, 0);
    fn_80216AAC((char*)this + 0x424, 0);
}

// NONMATCHING: 98% register allocation of the second loop (logic verified)
void K3D_RL_PoolOldGen::PostProcess() {
    unsigned char count = FLD(unsigned char, this, 0x434);
    if (FLD(unsigned char, this, 0x435) != 0) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < count; i++) {
            void** e = (void**)(FLD(char*, this, 0x8) + off);
            ((K3D_RL_VObjA*)e)->f2();
            off += 0x394;
        }
    }
    unsigned long offA = 0, offS = 0;
    for (unsigned long i = 0; i < count; i++) {
        void** e = (void**)(FLD(char*, this, 0x3A0) + offA);
        ((K3D_RL_VObjA*)e)->f2();
        e = (void**)(FLD(char*, this, 0x3DC) + offA);
        ((K3D_RL_VObjA*)e)->f2();
        e = (void**)(FLD(char*, this, 0x3F4) + offA);
        ((K3D_RL_VObjA*)e)->f2();
        unsigned long* s;
        s = (unsigned long*)(FLD(char*, this, 0x3B8) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        s = (unsigned long*)(FLD(char*, this, 0x3C0) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        s = (unsigned long*)(FLD(char*, this, 0x3BC) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        s = (unsigned long*)(FLD(char*, this, 0x3C4) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        offA += 0x394;
        offS += 0x14;
    }
    ((K3D_RL_VObjA*)((char*)this + 0xC))->f2();
    ((K3D_RL_VObjA*)((char*)this + 0x3A4))->f2();
    if (FLD(unsigned long, this, 0x3D0) > 1) ((K3D_RL_VObjA*)((char*)this + 0x3C8))->f2();
    if (FLD(unsigned long, this, 0x3E8) > 1) ((K3D_RL_VObjA*)((char*)this + 0x3E0))->f2();
    if (FLD(unsigned long, this, 0x400) > 1) ((K3D_RL_VObjA*)((char*)this + 0x3F8))->f2();
}

// K3D_SymmetryData::Process: when the symmetry data is active, the instance returned by fn_80264B04 is appended
// to the render list's graphic-instance vector (list + 4).
class K3D_SymmetryData {
public:
    void Process(K3D_RenderList* list, K3D_VisualInstance* vi);
    unsigned long active;                  // +0x00
};

// NONMATCHING: 90% the temporary is stored to the stack before the null test in the target
void K3D_SymmetryData::Process(K3D_RenderList* list, K3D_VisualInstance* vi) {
    if (active != 0) {
        K3D_GraphicInstance* gi = fn_80264B04(this, vi);
        if (gi != 0) {
            TOOvector<K3D_GraphicInstance*, unsigned long, 0>* items = (TOOvector<K3D_GraphicInstance*, unsigned long, 0>*)((char*)list + 4);
            items->x_Add(gi);
        }
    }
}

extern "C" void fn_8028583C() {}

// K3D_tt_RenderParams default setup: stores the defaults, then clears the block (memset_generic(this,0,0xE4)).
struct K3D_tt_RenderParams {
    char p00[0x38];
    long f38;
    float f3c;
    float f40;
    long f44;
    float f48;
    float f4c;
    float f50;
    float f54;
    float f58;
    long f5c;
    long f60;
    long f64;
    unsigned long f68;
    float f6c;
    float f70;
};

extern "C" void* fn_80285840(void* self) {
    K3D_tt_RenderParams* p = (K3D_tt_RenderParams*)self;
    p->f38 = 0;
    p->f3c = 0.0f;
    p->f40 = 100.0f;
    p->f44 = -1;
    p->f48 = 0.0f;
    p->f4c = 0.0f;
    p->f50 = 1.0f;
    p->f54 = 0.0f;
    p->f58 = 0.5f;
    p->f5c = -0x1F30;
    p->f60 = -0x4F70;
    p->f64 = -0x2F50;
    p->f68 = 0xFFB0FFFF;
    p->f6c = 3.0f;
    p->f70 = 0.5f;
    memset_generic(self, 0, 0xE4);
    return self;
}

// K3D::RenderViewport(bool): the viewpoint counter is cleared, the optional fn_80285C44 pass runs when the
// counter flag is set, the render root is rendered and the saved flag restored.
extern "C" void fn_802858E4(K3D* self, bool b) {
    FLD(unsigned long, self, 0x1AAB8) = 0;
    unsigned long saved = FLD(unsigned long, self, 0xDC);
    if (FLD(unsigned long, self, 0x1AABC) != 0) {
        fn_80285C44(self, b);
    }
    FLD(unsigned long, self, 0xDC) = 0;
    self->Render2D();
    FLD(unsigned long, self, 0xDC) = saved;
    fn_8027CC88(FLD(long, self, 0x19E74));
}

// K3D::RenderViewpoint(bool): clears the viewpoint counter and tail-calls the body fn_80285C44.
void K3D::RenderViewpoint(bool b) {
    FLD(unsigned long, this, 0x1AAB8) = 0;
    fn_80285C44(this, b);
}

// Viewpoint body (fn_80285C44): nesting counter, visibility pass, then the sub-object updates.
// NONMATCHING: 94% 4 bytes short; frame and register allocation differ (logic verified)
extern "C" void fn_80285C44(K3D* self, bool b) {
    unsigned long e8 = FLD(unsigned long, self, 0xE8);
    unsigned long depth = FLD(unsigned long, self, 0x1AAB8);
    FLD(unsigned long, self, 0x1AAB8) = depth + 1;
    FLD(unsigned long, self, 0xFC) = 0;
    FLD(void*, self, 0x8E8) = (char*)self + 0x8EC;
    FLD(unsigned long, self, 0xEC) = e8;
    lbl_8054E090->ComputeVisibility((K3D_RenderListPool*)((char*)self + 0x8EC));
    ((K3D_RL_VIface*)FLD(void*, self, 0x8E8))->f3();
    ((K3D_RL_VIface*)FLD(void*, self, 0x110))->f5((char*)FLD(void*, self, 0x8E8) + 0x3A4);
    self->vf22(b);
    if (FLD(void*, self, 0x19E50) != 0 && FLD(unsigned long, self, 0x19E4C) != 0) {
        unsigned long bit = fn_802825D4(self);
        if (FLD(unsigned char, self, 0x19E48) & (1 << bit)) {
            ((K3D_RL_VIface*)FLD(void*, self, 0x19E50))->f7();
        }
    }
    ((K3D_RL_VIface*)FLD(void*, self, 0x108))->f5((char*)FLD(void*, self, 0x8E8) + 0xC);
    fn_80217D04(FLD(void*, self, 0x12C), (char*)FLD(void*, self, 0x8E8) + 0x40C, 0);
    fn_8028595C(self);
    fn_80207A84(FLD(void*, lbl_8054E178, 0x118), 1);
    ((K3D_RL_VIface*)FLD(void*, self, 0x118))->f5((char*)FLD(void*, self, 0x8E8) + 0x3E0);
    if (FLD(void*, self, 0x19E50) != 0 && FLD(unsigned long, self, 0x19E4C) == 0) {
        unsigned long bit = fn_802825D4(self);
        if (FLD(unsigned char, self, 0x19E48) & (1 << bit)) {
            ((K3D_RL_VIface*)FLD(void*, self, 0x19E50))->f7();
        }
    }
    FLD(unsigned long, self, 0x1AAB8) = FLD(unsigned long, self, 0x1AAB8) - 1;
}

void K3D::VP_SetViewPoints(K3D_tt_ViewPoint* vp) {
    if (vp->mode == 5) {
        lbl_8054E178->vf47();
    }
    memcpy((char*)this + 0x73c, vp, 0x118);
}

void K3D::VP_SetParam(unsigned long kind, unsigned long v, unsigned long idx) {
    switch (kind) {
    case 1:
        switch (idx) {
        case 1: FLD(unsigned long, this, 0x830) = v; break;
        case 2: FLD(unsigned long, this, 0x834) = v; break;
        case 3: FLD(unsigned long, this, 0x838) = v; break;
        case 4: FLD(unsigned long, this, 0x83c) = v; break;
        }
        break;
    case 2:
        switch (idx) {
        case 1: FLD(unsigned long, this, 0x840) = v; break;
        case 2: FLD(unsigned long, this, 0x844) = v; break;
        case 3: FLD(unsigned long, this, 0x848) = v; break;
        case 4: FLD(unsigned long, this, 0x84c) = v; break;
        }
        break;
    case 3:
        FLD(unsigned long, this, 0x740) = idx;
        break;
    }
}

unsigned long K3D::VP_u32_GetParam(unsigned long kind, unsigned long idx) {
    switch (kind) {
    case 1:
        switch (idx) {
        case 1: return FLD(unsigned long, this, 0x830);
        case 2: return FLD(unsigned long, this, 0x834);
        case 3: return FLD(unsigned long, this, 0x838);
        case 4: return FLD(unsigned long, this, 0x83c);
        }
        return -1;
    case 2:
        switch (idx) {
        case 1: return FLD(unsigned long, this, 0x840);
        case 2: return FLD(unsigned long, this, 0x844);
        case 3: return FLD(unsigned long, this, 0x848);
        case 4: return FLD(unsigned long, this, 0x84c);
        }
        return -1;
    case 3:
        return FLD(unsigned long, this, 0x740);
    }
    return -1;
}

void K3D::BVO_SetBgVideO(K3D_texpro_video* v) { FLD(K3D_texpro_video*, this, 0x19E50) = v; }
void K3D::BVO_SetViewports(unsigned char v) { FLD(unsigned char, this, 0x19E48) = v; }
void K3D::BVO_SetPlayOnBackground(unsigned long v) { FLD(unsigned long, this, 0x19E4C) = v; }
