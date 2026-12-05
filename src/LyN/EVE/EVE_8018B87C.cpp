// Script API / event (EVE) camera-event dispatch, CAMOrder (OrientTo / Rumble) load/duplicate/init helpers and f32_OptCos / f32_OptSin, packet D0531, 0x8018B87C-0x8018D804 (part of a larger TU).
#include "LyN/lyn.h"

struct MTH_tt_Curve;
extern char lbl_804A807C[0x480];       // K3D heap
extern "C" void fn_800403C4(void* heap, void* p);
struct EVE_tt_BaseEvent { char pad0[0x1c]; };

// Event parameter (stride 0x1C): f00 start, u6 flags, obj8 object, f18 duration.
struct EVE_tt_Param {
    float f00;
    unsigned short u4;
    unsigned short u6;
    void* obj8;
    void* c0c;
    char pad10[8];
    float f18;
};
struct EVE_tt_ListParams {
    char pad00[8];
    void* obj8;
    EVE_tt_Param* params;
};
struct EVE_tt_Track {
    char* items;
    char pad04[4];
    unsigned short count8;
    unsigned short flagsA;
    char pad0c[0x20 - 0x0c];
};
// Camera event (stride 0xC): type at +4, view id byte at +6, flags byte at +7, payload at +8.
struct EVE_tt_CameraEvent {
    unsigned short v0;
    unsigned short flags2;
    unsigned short type4;
    unsigned char b6;
    unsigned char b7;
    void* payload8;
};
// Interpolated camera payload: FOV at +0x1C.
struct EVE_CamInterpPayload { char pad0[0x1c]; float fov1c; };
// Order payload: the CAMOrder object at +4.
struct EVE_CamOrderPayload { char pad0[4]; void* obj4; };

// Virtual slots shared by the CAMOrder subclasses (slot = 8 + 4*index).
struct CAMOrder_VT {
    virtual void vf0();
    virtual void vf1(long a, long b);
    virtual void vf2(EVE_tt_ListParams* lp, EVE_tt_Param* p, unsigned short flags, float f1, float f2);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};

// ---- CAMOrder_OrientTo (object size 0x28) ----
struct CAMOrder_OrientTo {
    void* vt0;                  // +0x00 vtable pointer
    unsigned long f04;          // +0x04
    unsigned long f08;          // +0x08
    unsigned long f0c;          // +0x0C
    MTH_tt_Vector3 v10;         // +0x10
    signed char f1c;            // +0x1C
    void* f20;                  // +0x20 curve
    unsigned long f24;          // +0x24

    CAMOrder_OrientTo* po_Duplicate() const;
    unsigned long* Load(unsigned long* p);
    void Resolve(unsigned long ul);
    void InitializeParameters();
    ~CAMOrder_OrientTo();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// ---- CAMOrder_Rumble (object size 0x58) ----
struct CAMOrder_Rumble {
    void* vt0;                  // +0x00 vtable pointer
    unsigned long f04;          // +0x04
    unsigned long f08;          // +0x08
    float f0c;                  // +0x0C
    float f10;                  // +0x10
    float f14;                  // +0x14
    float f18;                  // +0x18
    float f1c;                  // +0x1C
    float f20;                  // +0x20
    unsigned long f24;          // +0x24
    unsigned long f28;          // +0x28
    unsigned long f2c;          // +0x2C
    unsigned long f30;          // +0x30 variables block (0x28 bytes from +0x30)
    char pad34[0x24];

    CAMOrder_Rumble* po_Duplicate() const;
    unsigned long* Load(unsigned long* p);
    void InitializeParameters();
    void InitializeVariables();
    ~CAMOrder_Rumble();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct K3D_BasicCamera;

extern void* lbl_8054DD80;
extern void* lbl_8054DD84;             // universe
extern char lbl_804A807C[0x480];       // K3D heap
extern "C" char __vt__8CAMOrder[];
extern "C" char __vt__17CAMOrder_OrientTo[];
extern "C" char __vt__15CAMOrder_Rumble[];
extern "C" char __vt__14CAMOrder_Shake[];

extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" unsigned long* fn_802CC540(long which);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void fn_80137B4C(void* universe, void* a, unsigned long* v, unsigned long b, long c);
extern "C" unsigned long fn_8002CCDC(unsigned long** s, long n, long a, long b);
extern "C" float fn_8002CE54(unsigned long** s, long n, long a);
extern "C" void fn_8002CE84(void* dst, unsigned long** s, long n, long b);
extern "C" signed char fn_8002C964(unsigned long** s, long n, long a);
extern "C" void fn_8001594C(void* v);
extern "C" void* MTH_pt_CurveDuplicate__FPC12MTH_tt_Curve(const MTH_tt_Curve* c);
extern "C" unsigned long* MTH_CurveLoadBuffer__FPPUl(unsigned long** s);
extern "C" void fn_8018C044(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* ev);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);

struct EVE {
    static void CameraEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void CameraInterpEvent_Play(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* e);
    static long b_GetNextEventFOV_camera(EVE_tt_CameraEvent* e, float& f);
    static float f32_InterpoleTimeTrl_camera(EVE_tt_Param* p, EVE_tt_CameraEvent* e);
    static void* pt_GetCurveTrl_camera(EVE_tt_CameraEvent* e);
    static void* CameraOrderEvent_CreateOrder(unsigned long kind);
};

// ---- EVE::b_GetNextEventFOV_camera (60 bytes) ----
long EVE::b_GetNextEventFOV_camera(EVE_tt_CameraEvent* e, float& f) {
    switch (e->type4) {
    case 1: {
        EVE_CamInterpPayload* pl = (EVE_CamInterpPayload*)e->payload8;
        f = pl->fov1c;
        return 1;
    }
    case 2:
        return 0;
    default:
        return 0;
    }
}

// ---- EVE::f32_InterpoleTimeTrl_camera (84 bytes) ----
float EVE::f32_InterpoleTimeTrl_camera(EVE_tt_Param* p, EVE_tt_CameraEvent* e) {
    float* trl = (float*)pt_GetCurveTrl_camera(e);
    trl[2] = 0.0f;
    trl[0] = 0.0f;
    trl[1] = p->f18;
    trl[3] = 1.0f;
    return MTH_f32_CurveInterpolate((const MTH_tt_Curve*)trl, p->f00);
}

// ---- EVE::CameraEvent_Play (76 bytes) ----
void EVE::CameraEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p) {
    int t = ((EVE_tt_CameraEvent*)ev)->type4;
    switch (t) {
    case 1:
        CameraInterpEvent_Play(lp, tr, p, (EVE_tt_CameraEvent*)ev);
        break;
    case 2:
        fn_8018C044(lp, tr, p, (EVE_tt_CameraEvent*)ev);
        break;
    }
}

// ---- fn_8018C044 (160 bytes): forward the camera-order event to its CAMOrder object ----
extern "C" void fn_8018C044(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* ev) {
    CAMOrder_VT* o = (CAMOrder_VT*)((EVE_CamOrderPayload*)ev->payload8)->obj4;
    if (o != 0) {
        if ((p->u6 & 4) == 0) o->vf1(0, 1);
        o->vf2(lp, p, (unsigned short)ev->b6, p->f00, p->f18);
    }
}

// ---- EVE::CameraOrderEvent_CreateOrder (204 bytes) ----
void* EVE::CameraOrderEvent_CreateOrder(unsigned long kind) {
    void* r = 0;
    switch (kind) {
    case 1:
        r = fn_80076B78(0x28);
        if (r) {
            *(void**)r = __vt__8CAMOrder;
            *(void**)r = __vt__17CAMOrder_OrientTo;
        }
        break;
    case 2:
        r = fn_80076B78(0x58);
        if (r) {
            *(void**)r = __vt__8CAMOrder;
            *(void**)r = __vt__15CAMOrder_Rumble;
        }
        break;
    case 3:
        r = fn_80076B78(0x78);
        if (r) {
            *(void**)r = __vt__8CAMOrder;
            *(void**)r = __vt__14CAMOrder_Shake;
        }
        break;
    default:
        break;
    }
    return r;
}

// ---- CAMOrder_OrientTo::Load (316 bytes) ----
unsigned long* CAMOrder_OrientTo::Load(unsigned long* p) {
    unsigned long* cur = p;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    f04 = fn_8002CCDC(&cur, 2, 0, 0);
    if (n >= 2) {
        f08 = fn_8002CCDC(&cur, 2, 0, 0);
    } else {
        f08 = 0;
    }
    unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
    f0c = v;
    if (v != 0 || n < 2) {
        fn_8002CE84(&v10, &cur, 2, 0);
    } else {
        fn_8001594C(&v10);
    }
    f1c = fn_8002C964(&cur, 2, 0);
    if (fn_8002CCDC(&cur, 2, 0, 0) != 0) {
        f20 = MTH_CurveLoadBuffer__FPPUl(&cur);
    } else {
        f20 = 0;
    }
    if (n > 2) {
        f24 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    return cur;
}

// ---- CAMOrder_OrientTo::Resolve (28 bytes) ----
void CAMOrder_OrientTo::Resolve(unsigned long ul) {
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (unsigned long*)((char*)this + 4), ul, 0);
}

// NONMATCHING: 94.7% register allocation of the vtable stores and the pool lookup differs
// ---- CAMOrder_OrientTo::po_Duplicate (184 bytes) ----
CAMOrder_OrientTo* CAMOrder_OrientTo::po_Duplicate() const {
    unsigned long* t = fn_802CC540(0);
    unsigned long idx = t ? t[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
    void* raw = fn_800400DC(lbl_804A807C, 0x28, *(void**)(lbl_804A807C + idx * 0x2c + 0x3c));
    CAMOrder_OrientTo* p = (CAMOrder_OrientTo*)raw;
    if (p) {
        *(void**)p = __vt__8CAMOrder;
        *(void**)p = __vt__17CAMOrder_OrientTo;
    }
    memcpy(&p->f04, &f04, 0x24);
    if (f20 != 0) {
        p->f20 = MTH_pt_CurveDuplicate__FPC12MTH_tt_Curve((const MTH_tt_Curve*)f20);
    }
    return p;
}

// ---- CAMOrder_OrientTo::InitializeParameters (80 bytes) ----
void CAMOrder_OrientTo::InitializeParameters() {
    f04 = 0;
    f08 = 0;
    f0c = 0;
    fn_8001594C(&v10);
    f1c = 0x32;
    f20 = 0;
    f24 = 0;
}

// ---- fn_8018C980 (4 bytes): CAMOrder_OrientTo::InitializeVariables, empty ----
extern "C" void fn_8018C980() {
}

// ---- CAMOrder_OrientTo::~CAMOrder_OrientTo (80 bytes) ----
CAMOrder_OrientTo::~CAMOrder_OrientTo() {
}

// ---- CAMOrder_Rumble::Load (340 bytes) ----
unsigned long* CAMOrder_Rumble::Load(unsigned long* p) {
    unsigned long* cur = p;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    f04 = fn_8002CCDC(&cur, 2, 0, 0);
    f08 = fn_8002CCDC(&cur, 2, 0, 0);
    f0c = fn_8002CE54(&cur, 2, 0);
    f10 = fn_8002CE54(&cur, 2, 0);
    f14 = fn_8002CE54(&cur, 2, 0);
    f18 = fn_8002CE54(&cur, 2, 0);
    f1c = fn_8002CE54(&cur, 2, 0);
    f20 = fn_8002CE54(&cur, 2, 0);
    f24 = fn_8002CCDC(&cur, 2, 0, 0);
    f28 = fn_8002CCDC(&cur, 2, 0, 0);
    if (n > 1) {
        f2c = fn_8002CCDC(&cur, 2, 0, 0);
    }
    ((CAMOrder_VT*)this)->vf7();
    return cur;
}

// NONMATCHING: 94.6% register allocation of the vtable stores and the pool lookup differs
// ---- CAMOrder_Rumble::po_Duplicate (180 bytes) ----
CAMOrder_Rumble* CAMOrder_Rumble::po_Duplicate() const {
    unsigned long* t = fn_802CC540(0);
    unsigned long idx = t ? t[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
    void* raw = fn_800400DC(lbl_804A807C, 0x58, *(void**)(lbl_804A807C + idx * 0x2c + 0x3c));
    CAMOrder_Rumble* p = (CAMOrder_Rumble*)raw;
    if (p) {
        *(void**)p = __vt__8CAMOrder;
        *(void**)p = __vt__15CAMOrder_Rumble;
    }
    memcpy(&p->f04, &f04, 0x2c);
    memcpy(&p->f30, &f30, 0x28);
    return p;
}

// ---- CAMOrder_Rumble::InitializeParameters (88 bytes) ----
void CAMOrder_Rumble::InitializeParameters() {
    f04 = 20;
    f08 = 20;
    f0c = 6.0f;
    f10 = 3.0f;
    f14 = 7.0f;
    f18 = 0.15f;
    f1c = 0.2f;
    f20 = 0.25f;
    f24 = 15;
    f28 = 40;
    f2c = 0;
}

// ---- CAMOrder_Rumble::InitializeVariables (64 bytes) ----
void CAMOrder_Rumble::InitializeVariables() {
    memset(&f30, 0, 0x28);
    f30 = 1;
}

// ---- fn_8018D108 (4 bytes): CAMOrder_Rumble::Resolve, empty ----
extern "C" void fn_8018D108() {
}

// ---- CAMOrder_Rumble::~CAMOrder_Rumble (80 bytes) ----
CAMOrder_Rumble::~CAMOrder_Rumble() {
}

// NONMATCHING: 74.5% logic verified branch by branch, register allocation and constant loads differ
// ---- f32_OptCos (156 bytes): cosine approximation on [0, 2pi) ----
extern "C" float fn_8018D6BC(float x) {
    float t;
    float r;
    float pi = 3.1415927f;
    float half = 1.5707964f;
    float c = 0.03705f;
    float d = 0.4967f;
    if (x <= pi) {
        if (x <= half) {
            t = x * x;
            r = ((c * t) - d) * t + 1.0f;
        } else {
            t = half - (x - half);
            t = t * t;
            r = ((c * t) - d) * t + 1.0f;
            r = -r;
        }
    } else if (x < 4.712389f) {
        t = x - pi;
        t = t * t;
        r = ((c * t) - d) * t + 1.0f;
        r = -r;
    } else {
        t = half - (x - 4.712389f);
        t = t * t;
        r = ((c * t) - d) * t + 1.0f;
    }
    return r;
}

// NONMATCHING: 77.0% logic verified branch by branch, register allocation and constant loads differ
// ---- f32_OptSin (172 bytes): sine approximation on [0, 2pi) ----
extern "C" float fn_8018D758(float x) {
    float t;
    float r;
    float pi = 3.1415927f;
    float half = 1.5707964f;
    float c = 0.00761f;
    float d = 0.16605f;
    if (x <= pi) {
        if (x <= half) {
            t = x * x;
            r = ((((c * t) - d) * t) + 1.0f) * x;
        } else {
            t = half - (x - half);
            r = ((((c * (t * t)) - d) * (t * t)) + 1.0f) * t;
        }
    } else if (x < 4.712389f) {
        t = x - pi;
        r = ((((c * (t * t)) - d) * (t * t)) + 1.0f) * t;
        r = -r;
    } else {
        t = half - (x - 4.712389f);
        r = ((((c * (t * t)) - d) * (t * t)) + 1.0f) * t;
        r = -r;
    }
    return r;
}

// Not written (no verified body): EVE::b_GetNextEventRot_camera (408), EVE::CameraInterpEvent_Play (1364),
// fn_8018C1B0 CAMOrder_OrientTo::Play (1392), CAMOrder_Rumble::Play (1172), CAMOrder_Shake::Play (1376).
// Their paired-single matrix/quaternion math did not decode reliably from the m2c draft.
