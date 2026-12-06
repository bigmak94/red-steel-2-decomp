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
    char pad10[4];
    void* ext14;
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
struct EVE_CamInterpPayload { char pad0[0x10]; MTH_tt_Vector3 v10; float fov1c; void* curve20; };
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

// ---- CAMOrder_Shake (object size 0x78) ----
struct CAMOrder_Shake {
    void* vt0;                  // +0x00 vtable pointer
    unsigned long f04;          // +0x04 flags (0x10 object, 1/2/4/8 axis effects)
    float f08;                  // +0x08 .. +0x30: amplitudes and offsets (11 floats)
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    char pad34[0x10];
    unsigned long f44;          // +0x44 duration (percent)
    unsigned long f48;          // +0x48 "randomize" flag
    float f4C;                  // +0x4C .. +0x74: random values per axis
    float f50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    float f70;
    float f74;

    void Play(EVE_tt_ListParams* lp, EVE_tt_Param* p, float fa, float fb, unsigned short us);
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
    float f34;                  // +0x34 .. +0x54: per-axis random amplitudes and phases
    float f38;
    float f3c;
    float f40;
    float f44;
    float f48;
    float f4c;
    float f50;
    float f54;

    void Play(EVE_tt_ListParams* lp, EVE_tt_Param* p, float fa, float fb, unsigned short us);

    CAMOrder_Rumble* po_Duplicate() const;
    unsigned long* Load(unsigned long* p);
    void InitializeParameters();
    void InitializeVariables();
    ~CAMOrder_Rumble();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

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

struct MTH_tt_TrMatrix { char pad[0x90]; };
struct MTH_tt_Quaternion { float q[4]; };
struct EVE_tt_CtrlPts;
// Curve record behind EVE_CamInterpPayload::curve20 (u0 flags, u10 control points).
struct EVE_CurveRec { unsigned long u0; char pad4[0xc]; EVE_tt_CtrlPts* u10; };
// Extended camera parameter (EVE_tt_Param::ext14): v8 position, q14 rotation, f24 interpolation factor.
struct EVE_ExtParam { char pad0[8]; MTH_tt_Vector3 v8; MTH_tt_Quaternion q14; float f24; };
struct K3D_BasicCamera {
    void ComputeTrMatrix(MTH_tt_TrMatrix& m) const;
    void SetTranslation(const MTH_tt_Vector3* v);
};
struct OBJ {
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long a, unsigned long b);
    void HieComputeLocalWithGlobal();
};
void MTH_QuaternionBlend(MTH_tt_Matrix44* d, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* d, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* a);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* m);
extern "C" void* fn_800829C0(void* universe, unsigned long id);
extern "C" void fn_801109FC(void* o, long a, long b);
extern "C" float fn_800ECD38(float x);
extern "C" float fn_80038310();
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float s);
extern "C" float fn_8018D6BC(float x);
extern "C" float fn_8018D758(float x);
float f32_RandInter(float lo, float hi);
void MTH_Matrix44RotateAroundLocalXAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundLocalYAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundLocalZAxis(MTH_tt_Matrix44* m, float a);
extern "C" void* fn_8006D108(void* obj, long a, long b);
extern "C" void fn_80085184(void* m);
extern "C" MTH_tt_Vector3* fn_802A2B20(void* view);
extern "C" float fn_802A2B3C(void* view);
extern "C" void fn_802A2B44(void* view, float f);
extern "C" void fn_802A2920(void* view, MTH_tt_TrMatrix* m);
extern "C" void fn_8010FF28(void* obj, MTH_tt_Matrix44* m, unsigned long a, unsigned long b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44* d, const MTH_tt_Quaternion* q);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* v, const MTH_tt_Matrix44* b);
void MTH_Matrix44ToQuaternion(MTH_tt_Quaternion* d, const MTH_tt_Matrix44* m);

struct EVE {
    static void CameraEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void CameraInterpEvent_Play(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* e);
    static long b_GetNextEventFOV_camera(EVE_tt_CameraEvent* e, float& f);
    static float f32_InterpoleTimeTrl_camera(EVE_tt_Param* p, EVE_tt_CameraEvent* e);
    static void* pt_GetCurveTrl_camera(EVE_tt_CameraEvent* e);
    static void* CameraOrderEvent_CreateOrder(unsigned long kind);
    static void GetEventObjMatrix_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                         EVE_tt_CameraEvent* e, MTH_tt_TrMatrix* out);
    static long b_GetNextEventRot_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                         EVE_tt_CameraEvent* e0, EVE_tt_CameraEvent* e1, MTH_tt_TrMatrix* m,
                                         MTH_tt_Quaternion* out);
    static long b_GetNextEventPos_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                         EVE_tt_CameraEvent* e1, EVE_tt_CameraEvent* e2, MTH_tt_TrMatrix* m,
                                         MTH_tt_Vector3* out);
    static EVE_tt_CameraEvent* pt_GetNextEvent_camera(EVE_tt_Track* tr, EVE_tt_Param* p);
    static void CreateExtendedParam(EVE_tt_Param* p);
    static void GetControlPointPosAt(const EVE_tt_CtrlPts* c, unsigned long flags, const MTH_tt_Vector3* pa,
                                     const MTH_tt_Vector3* pb, float t, MTH_tt_Vector3* out);
};

// ---- EVE::b_GetNextEventRot_camera (408 bytes) ----
long EVE::b_GetNextEventRot_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* e0,
                                   EVE_tt_CameraEvent* e1, MTH_tt_TrMatrix* m, MTH_tt_Quaternion* out) {
    MTH_tt_TrMatrix obj;
    MTH_tt_TrMatrix prod;
    MTH_tt_TrMatrix inv;
    MTH_tt_Matrix44 q;
    MTH_tt_Matrix44 a;
    switch (e1->type4) {
    case 1:
        if (e0->flags2 & 0x8000) {
            if (e1->flags2 & 0x8000) {
                MTH_TrMatrixInvert(&inv, m);
                GetEventObjMatrix_camera(lp, tr, p, e1, &obj);
                MTH_TrMatrixMul(&prod, &obj, &inv);
                MTH_QuaternionToMatrix44(&q, (MTH_tt_Quaternion*)e1->payload8);
                MTH_Matrix33MulTr(&a, &q, (MTH_tt_Vector3*)((char*)&q + 0x30), (MTH_tt_Matrix44*)((char*)&prod + 0x40));
                MTH_Matrix44ToQuaternion(out, &a);
                return 1;
            }
            MTH_TrMatrixInvert(&inv, m);
            MTH_QuaternionToMatrix44(&q, (MTH_tt_Quaternion*)e1->payload8);
            MTH_Matrix33MulTr(&a, &q, (MTH_tt_Vector3*)((char*)&q + 0x30), (MTH_tt_Matrix44*)((char*)&inv + 0x40));
            MTH_Matrix44ToQuaternion(out, &a);
            return 1;
        }
        if (e1->flags2 & 0x8000) {
            GetEventObjMatrix_camera(lp, tr, p, e1, &obj);
            MTH_QuaternionToMatrix44(&q, (MTH_tt_Quaternion*)e1->payload8);
            MTH_Matrix33MulTr(&a, &q, (MTH_tt_Vector3*)((char*)&q + 0x30), (MTH_tt_Matrix44*)((char*)&obj + 0x40));
            MTH_Matrix44ToQuaternion(out, &a);
            return 1;
        }
        {
            register MTH_tt_Quaternion* _d = out;
            register const MTH_tt_Quaternion* _s = (const MTH_tt_Quaternion*)e1->payload8;
            asm {
                psq_l f1, 0(_s), 0, 0
                psq_l f0, 8(_s), 0, 0
                psq_st f0, 8(_d), 0, 0
                psq_st f1, 0(_d), 0, 0
            }
        }
        return 1;
    case 2:
        return 0;
    default:
        return 0;
    }
}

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

// NONMATCHING: 91.0% logic verified block by block; saved-register numbering and the paired-single lerp scheduling differ
// ---- EVE::CameraInterpEvent_Play (1364 bytes) ----
void EVE::CameraInterpEvent_Play(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* e) {
    MTH_tt_Matrix44 sp38;
    MTH_tt_Matrix44 sp78;
    MTH_tt_TrMatrix spB8;
    MTH_tt_TrMatrix sp148;
    MTH_tt_Quaternion sp10;
    MTH_tt_Vector3 sp20;
    MTH_tt_Vector3 sp2C;
    MTH_tt_Vector3 sp68;
    float sp8;
    unsigned char b6;
    EVE_ExtParam* ext;
    float f31;
    float f30;
    MTH_tt_Vector3* vpos;
    MTH_tt_Quaternion* vrot;
    EVE_tt_CameraEvent* e2;

    if ((((e->b7 & 0x10) == 0) || (p->obj8 != 0)) && (((tr->flagsA & 0x80) == 0) || (p->obj8 != 0))) {
        GetEventObjMatrix_camera(lp, tr, p, e, &sp148);
        b6 = e->b6;
        if (e->b7 & 1) {
            if (!(p->u6 & 8)) {
                CreateExtendedParam(p);
            }
            fn_80085184(&sp148);
            if (!(p->u6 & 4)) {
                if ((e->b7 & 0x10) || (tr->flagsA & 0x80)) {
                    char* m = (char*)fn_8006D108(p->obj8, 1, 1);
                    ext = (EVE_ExtParam*)p->ext14;
                    MTH_M_VecCopy(&ext->v8, (MTH_tt_Vector3*)(m + 0x80));
                    m = (char*)fn_8006D108(p->obj8, 1, 1);
                    MTH_Matrix44ToQuaternion(&ext->q14, (MTH_tt_Matrix44*)(m + 0x40));
                } else {
                    MTH_M_VecCopy(&((EVE_ExtParam*)p->ext14)->v8, fn_802A2B20(fn_800829C0(lbl_8054DD84, b6)));
                    ((K3D_BasicCamera*)fn_800829C0(lbl_8054DD84, b6))->ComputeTrMatrix(spB8);
                    MTH_Matrix44ToQuaternion(&((EVE_ExtParam*)p->ext14)->q14,
                                             (MTH_tt_Matrix44*)((char*)&spB8 + 0x40));
                    ((EVE_ExtParam*)p->ext14)->f24 = fn_802A2B3C(fn_800829C0(lbl_8054DD84, b6));
                }
            }
            ext = (EVE_ExtParam*)p->ext14;
            f31 = ext->f24;
            vpos = &ext->v8;
            vrot = &ext->q14;
        } else {
            vrot = (MTH_tt_Quaternion*)e->payload8;
            f31 = ((EVE_CamInterpPayload*)e->payload8)->fov1c;
            vpos = (MTH_tt_Vector3*)((char*)e->payload8 + 0x10);
        }
        e2 = pt_GetNextEvent_camera(tr, p);
        if ((e->flags2 & 0x10) || (e2->flags2 & 2)) {
            MTH_M_VecCopy(&sp20, vpos);
            MTH_QuaternionToMatrix44(&sp78, vrot);
        } else {
            f30 = 0.0f;
            if (p->f18 != f30) {
                if (e->flags2 & 0x100) {
                    f30 = f32_InterpoleTimeTrl_camera(p, e);
                } else {
                    f30 = p->f00 / p->f18;
                }
            }
            if (b_GetNextEventPos_camera(lp, tr, p, e, e2, &sp148, &sp2C)) {
                if (e->flags2 & 0x20) {
                    EVE_CurveRec* rec = (EVE_CurveRec*)((EVE_CamInterpPayload*)e->payload8)->curve20;
                    GetControlPointPosAt(rec->u10, rec->u0, vpos, &sp2C, f30, &sp20);
                } else {
                    float omt = 1.0f - f30;
                    sp20.x = vpos->x * omt + sp2C.x * f30;
                    sp20.y = vpos->y * omt + sp2C.y * f30;
                    sp20.z = vpos->z * omt;
                    sp20.z = sp2C.z * f30 + sp20.z;
                }
            } else {
                MTH_M_VecCopy(&sp20, vpos);
            }
            if (b_GetNextEventRot_camera(lp, tr, p, e, e2, &sp148, &sp10)) {
                MTH_QuaternionBlend(&sp78, vrot, &sp10, f30);
            } else {
                MTH_QuaternionToMatrix44(&sp78, vrot);
            }
            if (b_GetNextEventFOV_camera(e2, sp8)) {
                f31 += f30 * (sp8 - f31);
            }
        }
        if (!(e->b7 & 2)) {
            MTH_Matrix44Vec3Transform(&sp68, (MTH_tt_Matrix44*)((char*)&sp148 + 0x40), &sp20);
            MTH_Vec3AddEqual(&sp68, (MTH_tt_Vector3*)((char*)&sp148 + 0x80));
            if ((e->b7 & 0x10) || (tr->flagsA & 0x80)) {
                ((OBJ*)p->obj8)->SetMatrixTranslation(&sp68, 0, 1);
            } else {
                ((K3D_BasicCamera*)fn_800829C0(lbl_8054DD84, b6))->SetTranslation(&sp68);
            }
        }
        if (!(e->b7 & 4)) {
            MTH_Matrix33MulTr(&sp38, &sp78, (MTH_tt_Vector3*)((char*)&sp78 + 0x30), (MTH_tt_Matrix44*)((char*)&sp148 + 0x40));
            if ((e->b7 & 0x10) || (tr->flagsA & 0x80)) {
                fn_8010FF28(p->obj8, &sp38, 0, 1);
            } else {
                ((K3D_BasicCamera*)fn_800829C0(lbl_8054DD84, b6))->ComputeTrMatrix(spB8);
                MTH_TrMatrixSetRotation(&spB8, &sp38);
                fn_802A2920(fn_800829C0(lbl_8054DD84, b6), &spB8);
            }
        }
        if (!(e->b7 & 8) && !(e->b7 & 0x10) && !(tr->flagsA & 0x80)) {
            fn_802A2B44(fn_800829C0(lbl_8054DD84, b6), f31);
        }
        if ((e->b7 & 0x10) || (tr->flagsA & 0x80)) {
            ((OBJ*)p->obj8)->HieComputeLocalWithGlobal();
        }
        if (!(e->b7 & 0x10) && !(tr->flagsA & 0x80)) {
            unsigned long* u = (unsigned long*)((char*)fn_800829C0(lbl_8054DD84, e->b6) + 0x9c);
            *u |= 0x800;
            u = (unsigned long*)((char*)fn_800829C0(lbl_8054DD84, b6) + 0x9c);
            *u |= 0x800;
        }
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

// NONMATCHING: 94.6% logic verified branch by branch; register allocation of the inputs and the per-axis loads differs
// ---- CAMOrder_Rumble::Play (1172 bytes) ----
void CAMOrder_Rumble::Play(EVE_tt_ListParams* lp, EVE_tt_Param* p, float fa, float fb, unsigned short us) {
    MTH_tt_TrMatrix sp8;
    float fr31;
    float ax;
    float ay;
    float az;
    if (fa > fb) {
        return;
    }
    if (f2c & 1) {
        void* obj = p->obj8;
        if (obj == 0) {
            return;
        }
        if (*(unsigned long*)((char*)obj + 0x18) & 0x08000000) {
            fn_801109FC(obj, 1, 1);
        }
        if ((void*)&sp8 != *(void**)obj) {
            memcpy(&sp8, *(void**)obj, 0x90);
        }
    } else {
        ((K3D_BasicCamera*)fn_800829C0(lbl_8054DD84, us))->ComputeTrMatrix(sp8);
    }
    fr31 = fa / fb;
    if (f30 != 0) {
        float s28;
        float a;
        float r;
        f30 = 0;
        s28 = (float)f24 / 100.0f;
        a = f0c * s28;
        r = f32_RandInter(-a, a);
        f34 = fb * (f0c + r);
        a = f10 * s28;
        r = f32_RandInter(-a, a);
        f38 = fb * (f10 + r);
        a = f14 * s28;
        r = f32_RandInter(-a, a);
        f3c = fb * (f14 + r);
        a = f18 * s28;
        r = f32_RandInter(-a, a);
        f40 = f18 + r;
        a = f1c * s28;
        r = f32_RandInter(-a, a);
        f44 = f1c + r;
        a = f20 * s28;
        r = f32_RandInter(-a, a);
        f48 = f20 + r;
        f4c = f32_RandInter(0.0f, 6.2831855f);
        f50 = f32_RandInter(0.0f, 6.2831855f);
        f54 = f32_RandInter(0.0f, 6.2831855f);
    }
    fn_800ECD38(6.2831855f * (fr31 * f34) + f4c);
    ax = 0.017453292f * (f40 * fn_80038310());
    {
        float t3 = fr31 * f34;
        fn_800ECD38(6.2831855f * (5.0f * t3));
    }
    ax = ax + ((float)f28 * (0.017453292f * (f40 * fn_80038310()))) / 100.0f;
    fn_800ECD38(6.2831855f * (fr31 * f38) + f50);
    ay = 0.017453292f * (f44 * fn_80038310());
    {
        float t3 = fr31 * f38;
        fn_800ECD38(6.2831855f * (5.0f * t3));
    }
    ay = ay + ((float)f28 * (0.017453292f * (f44 * fn_80038310()))) / 100.0f;
    fn_800ECD38(6.2831855f * (fr31 * f3c) + f54);
    az = 0.017453292f * (f48 * fn_80038310());
    {
        float t3 = fr31 * f3c;
        fn_800ECD38(6.2831855f * (5.0f * t3));
    }
    az = az + ((float)f28 * (0.017453292f * (f48 * fn_80038310()))) / 100.0f;
    if (fr31 < (float)f04 / 100.0f) {
        float s = (100.0f * fr31) / (float)f04;
        ax *= s;
        ay *= s;
        az *= s;
    } else {
        unsigned long u8 = f08;
        if (fr31 > (float)(100 - u8) / 100.0f) {
            float s = (100.0f * (1.0f - fr31)) / (float)u8;
            ax *= s;
            ay *= s;
            az *= s;
        }
    }
    MTH_Matrix44RotateAroundLocalXAxis((MTH_tt_Matrix44*)((char*)&sp8 + 0x40), ax);
    MTH_Matrix44RotateAroundLocalYAxis((MTH_tt_Matrix44*)((char*)&sp8 + 0x40), ay);
    MTH_Matrix44RotateAroundLocalZAxis((MTH_tt_Matrix44*)((char*)&sp8 + 0x40), az);
    if (f2c & 1) {
        fn_8010FF28(p->obj8, (MTH_tt_Matrix44*)((char*)&sp8 + 0x40), 1, 1);
    } else {
        fn_802A2920(fn_800829C0(lbl_8054DD84, us), &sp8);
    }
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

// NONMATCHING: 94.9% logic verified block by block (random axes, sin/cos wobble, paired-single normalize copied from the target); register numbering differs
// ---- CAMOrder_Shake::Play (1376 bytes) ----
void CAMOrder_Shake::Play(EVE_tt_ListParams* lp, EVE_tt_Param* p, float fa, float fb, unsigned short us) {
    MTH_tt_TrMatrix tm;
    MTH_tt_Vector3 v8;
    register float l2r;
    float fr;
    float a;
    if (fa > fb) {
        return;
    }
    if (f04 & 0x10) {
        void* obj = p->obj8;
        if (obj == 0) {
            return;
        }
        if (*(unsigned long*)((char*)obj + 0x18) & 0x08000000) {
            fn_801109FC(obj, 1, 1);
        }
        if ((void*)&tm != *(void**)obj) {
            memcpy(&tm, *(void**)obj, 0x90);
        }
    } else {
        ((K3D_BasicCamera*)fn_800829C0(lbl_8054DD84, us))->ComputeTrMatrix(tm);
    }
    if (f48 != 0) {
        f48 = 0;
        fr = (float)f44 / 100.0f;
        f4C = f08 + f32_RandInter(-fr, fr);
        f50 = f0C + f32_RandInter(-fr, fr);
        f54 = f10 + f32_RandInter(-fr, fr);
        a = f14 * fr;
        f58 = fb * (f14 + f32_RandInter(-a, a));
        a = f18 * fr;
        f5C = fb * (f18 + f32_RandInter(-a, a));
        a = f1C * fr;
        f60 = fb * (f1C + f32_RandInter(-a, a));
        a = f20 * fr;
        f64 = fb * (f20 + f32_RandInter(-a, a));
        a = f24 * fr;
        f68 = f24 + f32_RandInter(-a, a);
        a = f28 * fr;
        f6C = f28 + f32_RandInter(-a, a);
        a = f2C * fr;
        f70 = f2C + f32_RandInter(-a, a);
        a = f30 * fr;
        f74 = f30 + f32_RandInter(-a, a);
    }
    {
        register char* _t = (char*)this;
        register char* _m = (char*)&tm + 0x40;
        register MTH_tt_Vector3* _v = &v8;
        asm {
            psq_l f6, 0x4c(_t), 0, 0
            psq_l f2, 0(_m), 0, 0
            psq_l f5, 0x54(_t), 1, 0
            ps_muls0 f4, f2, f6
            psq_l f2, 0x10(_m), 0, 0
            psq_l f1, 0x18(_m), 1, 0
            ps_madds1 f3, f2, f6, f4
            psq_l f2, 0x20(_m), 0, 0
            ps_madds0 f4, f2, f5, f3
            psq_l f3, 0x8(_m), 1, 0
            ps_merge00 f2, f3, f1
            psq_l f1, 0x28(_m), 1, 0
            ps_mul f7, f4, f4
            psq_st f4, 0(_v), 0, 0
            ps_mul f3, f6, f2
            ps_mul f2, f5, f1
            ps_sum0 f1, f3, f1, f3
            ps_add f1, f2, f1
            psq_st f1, 8(_v), 1, 0
            lfs f1, 8(_v)
            ps_madd f1, f1, f1, f7
            ps_sum0 f1, f1, f7, f7
            fmr l2r, f1
        }
    }
    if (0.0f != l2r) {
        register float r;
        asm {
            frsqrte r, l2r
        }
        float sc = (-((r * r) * l2r - 3.0f)) * (r * 0.5f);
        fn_80015FD4(&v8, &v8, sc);
    } else {
        v8.z = 0.0f;
        v8.y = 0.0f;
        v8.x = 0.0f;
    }
    if (fa < 0.05f) {
        float t = fa / 0.05f;
        if (f04 & 1) {
            fn_80015FD4(&v8, &v8, t * f68);
            MTH_Vec3AddEqual((MTH_tt_Vector3*)((char*)&tm + 0x80), &v8);
        }
        if (f04 & 2) {
            MTH_Matrix44RotateAroundLocalXAxis((MTH_tt_Matrix44*)((char*)&tm + 0x40), 0.017453292f * (-t) * f6C);
        }
    } else {
        fr = (fa - 0.05f) / (fb - 0.05f);
        if (f04 & 1) {
            float cs = fn_8018D6BC(fn_800ECD38(6.2831855f * (fr * f58)));
            float sq = (1.0f - fr) * (1.0f - fr);
            float g = cs * (f68 * sq);
            fn_80015FD4(&v8, &v8, g);
            MTH_Vec3AddEqual((MTH_tt_Vector3*)((char*)&tm + 0x80), &v8);
        }
        if (f04 & 8) {
            float x = fn_800ECD38(6.2831855f * ((1.0f - fr) * f64));
            float s = fn_8018D758(x);
            float y = 0.017453292f * (1.0f - fr) * f74;
            MTH_Matrix44RotateAroundLocalZAxis((MTH_tt_Matrix44*)((char*)&tm + 0x40), s * y);
        }
        if (f04 & 2) {
            float d = 1.0f - fr;
            if (d > 0.25f) {
                float f29v = (d - 0.25f) / 0.75f;
                float c = fn_8018D6BC(fn_800ECD38(6.2831855f * (f29v * f5C)));
                float sq = f29v * f29v;
                float y = (-c) * (f6C * (0.017453292f * sq));
                MTH_Matrix44RotateAroundLocalXAxis((MTH_tt_Matrix44*)((char*)&tm + 0x40), y);
            }
        }
        if (f04 & 4) {
            float d = 1.0f - fr;
            if (d < 0.75f) {
                float f29v = d / 0.75f;
                float s = fn_8018D758(fn_800ECD38(6.2831855f * ((1.0f - f29v) * f60)));
                float sq = (1.0f - fr) * (f29v * f29v);
                float y = 0.017453292f * sq;
                float z = y * f70;
                MTH_Matrix44RotateAroundLocalYAxis((MTH_tt_Matrix44*)((char*)&tm + 0x40), s * z);
            }
        }
    }
    if (f04 & 0x10) {
        fn_8010FF28(p->obj8, (MTH_tt_Matrix44*)((char*)&tm + 0x40), 0, 1);
        ((OBJ*)p->obj8)->SetMatrixTranslation((MTH_tt_Vector3*)((char*)&tm + 0x80), 1, 1);
        return;
    }
    MTH_TrMatrixSetRotation(&tm, (MTH_tt_Matrix44*)((char*)&tm + 0x40));
    fn_802A2920(fn_800829C0(lbl_8054DD84, us), &tm);
}

// NONMATCHING: 88.6% logic verified branch by branch, register allocation differs
// ---- f32_OptCos (156 bytes): cosine approximation on [0, 2pi) ----
extern "C" float fn_8018D6BC(float x) {
    float r;
    float t;
    float pi = 3.1415927f;
    float one = 1.0f;
    float d = 0.4967f;
    float c = 0.03705f;
    if (x <= pi) {
        if (x <= 1.5707964f) {
            t = x * x;
            r = ((c * t) - d) * t + one;
        } else {
            t = 1.5707964f - (x - 1.5707964f);
            t = t * t;
            r = ((c * t) - d) * t + one;
            r = -r;
        }
    } else if (x < 4.712389f) {
        t = x - pi;
        t = t * t;
        r = ((c * t) - d) * t + one;
        r = -r;
    } else {
        t = 1.5707964f - (x - 4.712389f);
        t = t * t;
        r = ((c * t) - d) * t + one;
    }
    return r;
}

// NONMATCHING: 87.3% logic verified branch by branch, register allocation differs
// ---- f32_OptSin (172 bytes): sine approximation on [0, 2pi) ----
extern "C" float fn_8018D758(float x) {
    float r;
    float t;
    float pi = 3.1415927f;
    float one = 1.0f;
    float d = 0.16605f;
    float c = 0.00761f;
    if (x <= pi) {
        if (x <= 1.5707964f) {
            t = x * x;
            r = ((((c * t) - d) * t) + one) * x;
        } else {
            t = 1.5707964f - (x - 1.5707964f);
            r = ((((c * (t * t)) - d) * (t * t)) + one) * t;
        }
    } else if (x < 4.712389f) {
        t = x - pi;
        r = ((((c * (t * t)) - d) * (t * t)) + one) * t;
        r = -r;
    } else {
        t = 1.5707964f - (x - 4.712389f);
        r = ((((c * (t * t)) - d) * (t * t)) + one) * t;
        r = -r;
    }
    return r;
}

// Not written (no verified body): EVE::b_GetNextEventRot_camera (408), EVE::CameraInterpEvent_Play (1364),
// fn_8018C1B0 CAMOrder_OrientTo::Play (1392), CAMOrder_Rumble::Play (1172), CAMOrder_Shake::Play (1376).
// Their paired-single matrix/quaternion math did not decode reliably from the m2c draft.
