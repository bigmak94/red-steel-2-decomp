// Script API / event (EVE) control-point, Bezier and camera-event helpers, packet D0423, 0x80189F50-0x8018B87C.
#include "LyN/lyn.h"

struct EVE_tt_CtrlPts { unsigned long numPts; MTH_tt_Vector3* pts; unsigned long* timeKeys; };
struct EVE_tt_ListTracks;
struct EVE_tt_ListParams;
struct EVE_tt_Param { float f0; unsigned short u4; unsigned short u6; char pad8[4]; void* c; char pad10[8]; float f18; };
struct EVE_tt_BaseEvent { char pad0[0x1c]; };
struct EVE_tt_CameraEvent { unsigned short v0; unsigned short flags2; unsigned short v4; unsigned short v6; unsigned long v8; };
struct MTH_tt_TrMatrix { char pad[0x90]; };
struct MTH_tt_Curve;

// Track entry (stride 0x20). Items are 12-byte records {u16 v0, u16 flags2, u16 v4, u16 v6, u32 v8}.
struct EVE_tt_TrackItem { unsigned short v0; unsigned short flags2; unsigned short v4; unsigned short v6; unsigned long v8; };
struct EVE_tt_Track {
    char* items;                 // 0x00
    char pad04[4];
    unsigned short count8;       // 0x08
    unsigned short flagsA;       // 0x0A
    unsigned char kindC;         // 0x0C
    char pad0d[7];
    unsigned long u14;           // 0x14
    unsigned long u18;           // 0x18
    unsigned short u1c;          // 0x1C
};
// Camera-interpolation payload (EVE_tt_TrackItem::v8) and order payload.
struct EVE_CamInterpPayload { char pad0[0x20]; void* curve20; };
struct EVE_CamOrderPayload { char pad0[4]; void* obj4; };
// Curve record (payload + 0x20, 0x14 bytes): flags, u4 (object/universe key), u8 (index / flags), uC (buffer), u10 (control points).
struct EVE_CurveRec { unsigned long u0; unsigned long u4; unsigned long u8; void* uC; EVE_tt_CtrlPts* u10; };
struct EVE_Virt { virtual void f0(long flags); virtual void f1(); virtual void f2(); virtual void* f3(unsigned long* cur); virtual void f4(long flags); };

struct EVE {
    static unsigned long u32_GetNumSegments(const EVE_tt_CtrlPts* c);
    static unsigned long u32_GetSegmentAt(const EVE_tt_CtrlPts* c, float t, float* localT);
    static void GetSegmentPts(const EVE_tt_CtrlPts* c, unsigned long seg, const MTH_tt_Vector3* pa,
                              const MTH_tt_Vector3* pb, const MTH_tt_Vector3*& o0, const MTH_tt_Vector3*& o1,
                              const MTH_tt_Vector3*& o2, const MTH_tt_Vector3*& o3);
    static void GetBezierPosAt(const EVE_tt_CtrlPts* c, const MTH_tt_Vector3* pa, const MTH_tt_Vector3* pb,
                               float t, MTH_tt_Vector3* out);
    static void GetControlPointPosAt(const EVE_tt_CtrlPts* c, unsigned long flags, const MTH_tt_Vector3* pa,
                                     const MTH_tt_Vector3* pb, float t, MTH_tt_Vector3* out);
    static void AnimSoundEvent_StopSoundWithAnim(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* ps);
    static void CameraEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void CameraInterpEvent_Destroy(EVE_tt_CameraEvent* e);
    static void CameraInterpEvent_DestroyExtended(EVE_tt_CameraEvent* e);
    static void CameraOrderEvent_Destroy(EVE_tt_CameraEvent* e);
    static void* pt_GetCurveTrl_camera(EVE_tt_CameraEvent* e);
    static void* pt_LoadControlPoints(unsigned long** cur);
    static unsigned long u32_GetNumTimeKeys(const EVE_tt_CtrlPts* c);
    static void DestroyControlPoints(EVE_tt_CtrlPts* c);
    static void CameraInterpEvent_Resolve(EVE_tt_Track* tr, EVE_tt_CameraEvent* e, unsigned long ul);
    static char* pt_GetNextEvent_camera(EVE_tt_Track* tr, EVE_tt_Param* p);
    static void ResolveEventTrl_camera(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void ActionEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p,
                                 float t);
    static char* ActionEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                       unsigned long* a, unsigned short* b);
    static char* CameraEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                       unsigned long* a, unsigned short* b);
    static char* CameraOrderEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_CameraEvent* e, unsigned long* cur);
    static void* CameraOrderEvent_CreateOrder(unsigned long kind);
    static void GetEventObjMatrix_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                         EVE_tt_CameraEvent* e, MTH_tt_TrMatrix* out);
    static long b_GetNextEventPos_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                         EVE_tt_CameraEvent* e1, EVE_tt_CameraEvent* e2, MTH_tt_TrMatrix* mtx,
                                         MTH_tt_Vector3* out);
};

extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float s);
void MTH_Vec3AddScale(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, float s);
void MTH_CurveDestroy(MTH_tt_Curve* c);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* d, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* a);
struct OBJ { void* pt_GetMatrixInit(); };
extern "C" void* fn_8006D108(void* obj, long a, long b);
extern "C" void fn_80085184(void* m);
extern "C" void* fn_80076DE4(void* universe, char* name, long kind, long flags);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" char* fn_8018AF20(EVE_tt_ListTracks* lt, EVE_tt_CameraEvent* e, unsigned long* cur);
extern "C" void fn_8002CE84(void* dst, unsigned long** cur, long type, long mode);
extern "C" void fn_8002D0AC(void* dst, unsigned long** cur, long type, long mode);
extern "C" void* MTH_CurveLoadBuffer__FPPUl(unsigned long** cur);
extern float lbl_8054F19C;
extern float lbl_8054F1A4;
extern "C" void fn_80083024(const char* fmt, ...);
extern "C" char* fn_80196688(EVE_tt_Track* tr, unsigned short idx);
extern "C" unsigned short fn_8002CC1C(unsigned long** cur, long type, long mode);
extern "C" long fn_8002C964(unsigned long** cur, long type, long mode);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, long type, long a, long b);
extern "C" void fn_800975E0(void* obj, unsigned short id, unsigned long v, long n);
extern "C" void fn_8009741C(void* obj, unsigned short id, unsigned long v, long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80083A44(void* obj, unsigned long slot, unsigned short id, unsigned long flags);
extern "C" void fn_80083464(void* obj, unsigned short id, unsigned char a, unsigned char b, unsigned char c,
                            unsigned long d, void* e, float f);
extern "C" void fn_80083370(void* obj, unsigned long k);
extern "C" void fn_8002D9B8(void* dst, unsigned long** cur, long n, long type, long flags);
extern "C" float fn_8002CE54(unsigned long** cur, long type, long mode);
extern "C" void* memset(void* p, int c, unsigned long n);
struct EVE_LT { char pad0[0x14]; unsigned long u14; };
extern char lbl_804A807C[];
extern "C" void fn_80137B4C(void* universe, void* a, unsigned long* v, unsigned long b, long c);
extern void* lbl_8054DD80;
extern void* lbl_8054DD84;


// Segment endpoints: the 4 points of the Bezier piece around seg (pa / pb are the outer ends).
// NONMATCHING: 96% seg==0 and n==1 branch load/store order differs
void EVE::GetSegmentPts(const EVE_tt_CtrlPts* c, unsigned long seg, const MTH_tt_Vector3* pa,
                        const MTH_tt_Vector3* pb, const MTH_tt_Vector3*& o0, const MTH_tt_Vector3*& o1,
                        const MTH_tt_Vector3*& o2, const MTH_tt_Vector3*& o3) {
    unsigned long n = u32_GetNumSegments(c);
    if (n == 1) {
        o0 = pa;
        o1 = c->pts;
        o2 = c->pts + 1;
        o3 = pb;
    } else if (seg == 0) {
        o0 = pa;
        o1 = c->pts;
        o2 = c->pts + 1;
        o3 = c->pts + 2;
    } else if (seg == n - 1) {
        unsigned long k = c->numPts;
        o0 = c->pts + (k - 3);
        o1 = c->pts + (k - 2);
        o2 = c->pts + (k - 1);
        o3 = pb;
    } else {
        unsigned long k = 3 * (seg - 1) + 2;
        const MTH_tt_Vector3* p = c->pts;
        o0 = p + k;
        o1 = p + (k + 1);
        o2 = p + (k + 2);
        o3 = p + (k + 3);
    }
}

// Flags bit 1 (0x2) = cubic through pa, pts[0], pts[1], pb; bit 0 (0x1) = quadratic through pa, pts[0], pb;
// bit 2 (0x4) = Bezier of the current segment (GetBezierPosAt).
void EVE::GetControlPointPosAt(const EVE_tt_CtrlPts* c, unsigned long flags, const MTH_tt_Vector3* pa,
                               const MTH_tt_Vector3* pb, float t, MTH_tt_Vector3* out) {
    if (flags & 2) {
        fn_80015FD4(out, pa, (1.0f - t) * ((1.0f - t) * (1.0f - t)));
        MTH_Vec3AddScale(out, out, c->pts, (1.0f - t) * ((3.0f * t) * (1.0f - t)));
        MTH_Vec3AddScale(out, out, c->pts + 1, (1.0f - t) * ((3.0f * t) * t));
        MTH_Vec3AddScale(out, out, pb, t * (t * t));
    } else if (flags & 1) {
        fn_80015FD4(out, pa, (1.0f - t) * (1.0f - t));
        MTH_Vec3AddScale(out, out, c->pts, (2.0f * t) * (1.0f - t));
        MTH_Vec3AddScale(out, out, pb, t * t);
    } else if (flags & 4) {
        GetBezierPosAt(c, pa, pb, t, out);
    }
}

// Cubic Bezier through the 4 points of the segment at parameter t (defined after its caller, as in the target).
void EVE::GetBezierPosAt(const EVE_tt_CtrlPts* c, const MTH_tt_Vector3* pa, const MTH_tt_Vector3* pb, float t,
                         MTH_tt_Vector3* out) {
    float lt;
    const MTH_tt_Vector3 *p0, *p1, *p2, *p3;
    u32_GetNumSegments(c);
    unsigned long seg = u32_GetSegmentAt(c, t, &lt);
    GetSegmentPts(c, seg, pa, pb, p0, p1, p2, p3);
    fn_80015FD4(out, p0, (1.0f - lt) * ((1.0f - lt) * (1.0f - lt)));
    MTH_Vec3AddScaleEqual(out, p1, (3.0f * lt) * ((1.0f - lt) * (1.0f - lt)));
    MTH_Vec3AddScaleEqual(out, p2, (1.0f - lt) * (3.0f * (lt * lt)));
    MTH_Vec3AddScaleEqual(out, p3, lt * (lt * lt));
}

// Cursor reader: pops from the stream at *a, fills the track entry; returns the advanced cursor.
// NONMATCHING: 92.6% cursor read and item store order differ
extern "C" char* fn_8018A2FC(EVE_tt_Track* tr, unsigned long idx, unsigned long* a, unsigned short* b) {
    unsigned long* cur = a;
    EVE_tt_TrackItem* item;
    if (tr->u18 & 0x80000000) {
        item = (EVE_tt_TrackItem*)fn_80196688(tr, (unsigned short)idx);
        if (!(tr->flagsA & 0x4000) || (unsigned short)idx == 0) {
            tr->u1c = fn_8002CC1C(&cur, 2, 0);
        }
        long v = (unsigned char)fn_8002C964(&cur, 2, 0);
        *(unsigned char*)item = (unsigned char)*b;
        *b = (unsigned short)(*b + v);
    } else {
        item = (EVE_tt_TrackItem*)fn_80196688(tr, (unsigned short)idx);
        if (!(tr->flagsA & 0x4000) || (unsigned short)idx == 0) {
            item->flags2 = fn_8002CC1C(&cur, 2, 0);
        } else {
            item->flags2 = ((EVE_tt_TrackItem*)fn_80196688(tr, 0))->flags2;
        }
        long v;
        if (item->flags2 & 0x1000) {
            v = (unsigned char)fn_8002C964(&cur, 2, 0);
        } else {
            v = fn_8002CC1C(&cur, 2, 0);
        }
        item->v0 = *b;
        *b = (unsigned short)(*b + v);
    }
    return (char*)cur;
}

// Byte/half read of an item value, size chosen by the item kind (2..4) and flags.
extern "C" unsigned long fn_8018A448(const char* it, const void* p) {
    switch ((unsigned char)it[0xc]) {
    case 2:
        if (*(const unsigned long*)(it + 0x18) & 0x20000) {
            if (*(const unsigned long*)(it + 0x18) & 0x80000000) return *(const unsigned char*)p;
            return *(const unsigned short*)p;
        }
        return *(const unsigned short*)p;
    case 3:
        if (*(const unsigned long*)(it + 0x18) & 0x20000) {
            if (*(const unsigned long*)(it + 0x18) & 0x80000000) return *(const unsigned char*)p;
            return *(const unsigned short*)p;
        }
        return *(const unsigned short*)p;
    case 4:
        if (*(const unsigned long*)(it + 0x18) & 0x20000) {
            if (*(const unsigned long*)(it + 0x18) & 0x80000000) return *(const unsigned char*)p;
            return *(const unsigned short*)p;
        }
        return *(const unsigned short*)p;
    default:
        return *(const unsigned short*)p;
    }
}

extern "C" void fn_8018A50C() {}

// Action event play: applies the event to the object slot selected by its id (kind 0xF objects only).
// NONMATCHING: 91% float operand order and register allocation
void EVE::ActionEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p,
                           float t) {
    char* obj = (char*)p->c;
    if (obj == 0) {
        return;
    }
    if (*(unsigned short*)(obj + 0xa) != 0xf) {
        return;
    }
    void** arr = *(void***)(obj + 0x20);
    if (arr == 0) {
        return;
    }
    unsigned char k = *((unsigned char*)ev + 0x10);
    if (k == 0) {
        if (!(p->u6 & 4)) {
            char* elem = (char*)arr[*(unsigned short*)((char*)ev + 8)];
            if (elem != 0) {
                unsigned long r9 = 0;
                if (*(unsigned char*)(elem + 0x142) & 4) {
                    r9 = 5;
                }
                char* slot = (char*)(*(void**)(obj + 0x30 + r9 * 4));
                *(unsigned short*)(slot + 0x1d0) = *(unsigned short*)((char*)ev + 0xa);
                *(float*)(slot + 0x1d4) = *(float*)((char*)ev + 0xc);
                unsigned long r8 = 0;
                if (!(p->u4 != 0 && *(unsigned short*)(slot + 0x1d0) == 0xffff)) {
                    r8 |= 5;
                }
                fn_80083A44(obj, r9, *(unsigned short*)((char*)ev + 8), r8);
            }
        }
    } else {
        if ((long)p->u4 < (long)tr->count8 - 2) {
            goto l644;
        }
        {
            float v2 = (float)*((unsigned char*)ev + 0x13) / 60.0f;
            float f0 = p->f18 - v2;
            if (!(p->f0 <= f0)) {
                goto l66c;
            }
        }
    l644:
        fn_80083464(obj, *(unsigned short*)((char*)ev + 8), *((unsigned char*)ev + 0x11),
                    *((unsigned char*)ev + 0x12), *((unsigned char*)ev + 0x13), 0, (char*)ev + 0x18,
                    *(float*)((char*)ev + 0x14));
        goto store;
    l66c:
        fn_80083370(obj, k);
    }
store:
    *(float*)(obj + 0xd8) = t;
}

// Action event load from the stream: 0x38-byte item in the track, returns the advanced cursor (0 on error).
// NONMATCHING: 94.6% float/int conversion scheduling differs
char* EVE::ActionEvent_pu32_Load(EVE_tt_ListTracks* ltv, EVE_tt_Track* tr, unsigned short idx, unsigned long* a,
                                 unsigned short* b) {
    EVE_LT* lt = (EVE_LT*)ltv;
    unsigned long* cur = (unsigned long*)fn_8018A2FC(tr, idx, a, b);
    char* item = tr->items + idx * 0x38;
    long r31;
    if ((unsigned char)fn_8002C964(&cur, 2, 0) == 0xff) {
        r31 = fn_8002CCDC(&cur, 2, 0, 0);
        if ((unsigned long)r31 > 3) {
            fn_80083024("[EVE]FAT5503: Can't load action info for trl $k%x, too recent for this LyN version (data version : %d, max supported : %d). 
", 0, r31, 3);
            return 0;
        }
        item[0x10] = (char)fn_8002C964(&cur, 2, 0);
    } else {
        item[0x10] = 0;
        r31 = 0;
    }
    *(unsigned short*)(item + 0x8) = (unsigned short)fn_8002CC1C(&cur, 2, 0);
    if ((unsigned long)r31 >= 2) {
        *(unsigned long*)(item + 0x4) = fn_8002CCDC(&cur, 2, 0, 0);
    } else {
        *(unsigned long*)(item + 0x4) = 0;
    }
    if ((unsigned long)r31 >= 3) {
        *(float*)(item + 0xc) = fn_8002CE54(&cur, 2, 0);
        *(unsigned short*)(item + 0xa) = (unsigned short)fn_8002CC1C(&cur, 2, 0);
        if (*(float*)(item + 0xc) < 0.0f) {
            *(float*)(item + 0xc) = 1.0f;
        }
    } else {
        *(float*)(item + 0xc) = 1.0f;
        *(unsigned short*)(item + 0xa) = 0xffff;
    }
    item[0x11] = (char)fn_8002C964(&cur, 2, 0);
    if ((unsigned long)r31 >= 1) {
        *(float*)(item + 0x14) = fn_8002CE54(&cur, 2, 0);
    } else {
        *(float*)(item + 0x14) = (float)(unsigned char)fn_8002C964(&cur, 2, 0) / 100.0f;
    }
    item[0x12] = (char)fn_8002C964(&cur, 2, 0);
    item[0x13] = (char)fn_8002C964(&cur, 2, 0);
    if (lt->u14 >= 6) {
        fn_8002D9B8(item + 0x18, &cur, 8, 2, 0);
    } else {
        fn_8002D9B8(item + 0x18, &cur, 4, 2, 0);
        memset(item + 0x28, 0, 0x10);
    }
    return (char*)cur;
}

// Event-type dispatch on a 0x8-byte record: types 1 and 2 call the sound native, type 3 also sets flag 8 first.
struct EVE_Ev8 { char pad0[4]; unsigned short type4; unsigned short id6; };
struct EVE_Flags4 { char pad0[4]; unsigned long flags4; };
struct EVE_Obj8 { char pad0[8]; unsigned long obj8; };
// NONMATCHING: 95.5% extra register copy of the event pointer
extern "C" void fn_8018A90C(void* unused, EVE_Ev8* e, EVE_Flags4* f, EVE_Obj8* a, EVE_Obj8* b) {
    if (e->type4 == 1) {
        goto call_741c;
    }
    if (e->type4 == 2) {
        goto call_75e0;
    }
    if (e->type4 != 3) {
        return;
    }
    f->flags4 |= 8;
call_741c:
    fn_8009741C((void*)a->obj8, e->id6, b->obj8, 4);
    return;
call_75e0:
    fn_800975E0((void*)a->obj8, e->id6, b->obj8, 4);
}

// Reads the optional tail of a track entry (flag 8 on the param record and last index), returns the cursor.
struct EVE_ParamHdr { char pad0[8]; unsigned long f8; char pad1[8]; unsigned long f14; };
extern "C" char* fn_8018A964(EVE_ParamHdr* p, EVE_tt_Track* tr, unsigned long idx, unsigned long* cur,
                             unsigned short* acc) {
    unsigned long* c2 = cur;
    long flag = 0;
    if (p->f8 & 8) {
        if ((long)(unsigned short)idx == (long)tr->count8 - 1) {
            flag = 1;
        }
    }
    char* ret = fn_8018A2FC(tr, (unsigned short)idx, c2, acc);
    c2 = (unsigned long*)ret;
    if (flag != 0) {
        if (p->f14 >= 0xd) {
            return ret;
        }
    }
    EVE_tt_TrackItem* e = (EVE_tt_TrackItem*)(tr->items + (unsigned short)idx * 12);
    e->v4 = fn_8002CC1C(&c2, 2, 0);
    e->v6 = fn_8002CC1C(&c2, 2, 0);
    e->v8 = fn_8002CCDC(&c2, 2, 0, 0);
    return (char*)c2;
}

// Sound-stop pass over the track list (track kind 0xF = sound): clears flag 8 of ps and stops matching items.
void EVE::AnimSoundEvent_StopSoundWithAnim(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* ps) {
    struct Lst { EVE_tt_Track* tracks; unsigned long count; };
    struct Prm { char pad0[4]; unsigned long flags4; char pad8[4]; char* arr; };
    struct Ent { char pad0[8]; unsigned long obj8; };
    const Lst* l = (const Lst*)lt;
    Prm* p = (Prm*)ps;
    if (p->flags4 & 8) {
        p->flags4 &= ~8;
        for (unsigned long i = 0; i < l->count; i++) {
            EVE_tt_Track* tr = &l->tracks[i];
            if (tr->kindC == 0xf) {
                Ent* e = (Ent*)(p->arr + i * 0x1c);
                for (unsigned long j = 0; j < tr->count8; j++) {
                    EVE_tt_TrackItem* it = (EVE_tt_TrackItem*)(tr->items + j * 12);
                    if (!(it->flags2 & 2) && it->v4 == 3) {
                        fn_800975E0((void*)e->obj8, it->v6, it->v8, 4);
                    }
                }
            }
        }
    }
}

// Camera event of a track entry: destroy the payload by kind (1 = interp, 2 = order), then clear flags.
void EVE::CameraEvent_Destroy(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_TrackItem* e = (EVE_tt_TrackItem*)(tr->items + (unsigned long)idx * 12);
    if (!(e->flags2 & 2)) {
        switch (e->v4) {
        case 1:
            CameraInterpEvent_Destroy((EVE_tt_CameraEvent*)e);
            break;
        case 2:
            CameraOrderEvent_Destroy((EVE_tt_CameraEvent*)e);
            break;
        }
    }
    e->flags2 = 0;
}

// Interp payload release: extended part first, then the curve (flag 0x100), then the payload block.
void EVE::CameraInterpEvent_Destroy(EVE_tt_CameraEvent* e) {
    EVE_CamInterpPayload* p = (EVE_CamInterpPayload*)e->v8;
    if (!p) {
        return;
    }
    if (e->flags2 & 0x80a0) {
        CameraInterpEvent_DestroyExtended(e);
    }
    if (e->flags2 & 0x100) {
        MTH_CurveDestroy((MTH_tt_Curve*)p->curve20);
        p->curve20 = 0;
    }
    fn_800403C4(lbl_804A807C, (void*)e->v8);
    e->v8 = 0;
}

// Extended interp release: control points (flag 0x20), the owning block, then clear the 0x80A0 bits.
// NONMATCHING: 95.7% payload pointer register allocation
void EVE::CameraInterpEvent_DestroyExtended(EVE_tt_CameraEvent* e) {
    if (e->flags2 & 0x80a0) {
        unsigned long r31 = 0;
        if (((EVE_CamInterpPayload*)e->v8)->curve20) {
            r31 = *(unsigned long*)((char*)((EVE_CamInterpPayload*)e->v8)->curve20 + 0xc);
            if (e->flags2 & 0x20) {
                DestroyControlPoints(*(EVE_tt_CtrlPts**)((char*)((EVE_CamInterpPayload*)e->v8)->curve20 + 0x10));
                fn_800403C4(lbl_804A807C, ((EVE_CamInterpPayload*)((EVE_CamInterpPayload*)e->v8)->curve20)->curve20);
            }
            fn_800403C4(lbl_804A807C, ((EVE_CamInterpPayload*)e->v8)->curve20);
            ((EVE_CamInterpPayload*)e->v8)->curve20 = 0;
        }
        unsigned long f = e->flags2;
        e->flags2 = (unsigned short)(f & 0xffff7f5f);
        ((EVE_CamInterpPayload*)e->v8)->curve20 = (void*)r31;
    }
}

// Order payload release: virtual call on the object (flag 1 = free), clear it, then free the payload block.
// NONMATCHING: 96.6% one redundant compare on the payload pointer
void EVE::CameraOrderEvent_Destroy(EVE_tt_CameraEvent* e) {
    EVE_CamOrderPayload* p = (EVE_CamOrderPayload*)e->v8;
    if (p->obj4) {
        ((EVE_Virt*)p->obj4)->f0(1);
        ((EVE_CamOrderPayload*)e->v8)->obj4 = 0;
    }
    fn_800403C4(lbl_804A807C, (void*)e->v8);
    e->v8 = 0;
}

// Curve (or object curve) of a camera event: kind 1 reads the interp payload, kind 2 the order payload's object.
// NONMATCHING: 98.3% register allocation of the result
void* EVE::pt_GetCurveTrl_camera(EVE_tt_CameraEvent* e) {
    void* r5 = 0;
    switch (e->v4) {
    case 1: {
        EVE_CamInterpPayload* p = (EVE_CamInterpPayload*)e->v8;
        if (p) {
            if (e->flags2 & 0x80a0) {
                r5 = *(void**)((char*)p->curve20 + 0xc);
            } else {
                r5 = p->curve20;
            }
        }
        break;
    }
    case 2: {
        EVE_CamOrderPayload* p = (EVE_CamOrderPayload*)e->v8;
        if (*(unsigned long*)p == 1) {
            r5 = ((EVE_CamInterpPayload*)p->obj4)->curve20;
        }
        break;
    }
    }
    return r5;
}

// Camera event load from the stream: flag 0xFFFF escape, then kind-specific payload (1 = interp, 2 = order).
// NONMATCHING: 94.5% cursor register allocation
char* EVE::CameraEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* a,
                                 unsigned short* b) {
    unsigned long* cur = (unsigned long*)fn_8018A2FC(tr, idx, a, b);
    EVE_tt_CameraEvent* e = (EVE_tt_CameraEvent*)(tr->items + idx * 12);
    long v = fn_8002CC1C(&cur, 2, 0);
    if ((unsigned short)v == 0xffff) {
        long r31 = fn_8002CCDC(&cur, 2, 0, 0);
        e->v4 = (unsigned short)fn_8002CC1C(&cur, 2, 0);
        if ((unsigned long)r31 > 1) {
            fn_80083024("[EVE]FAT5502: Can't load camera info for trl $k%x, too recent for this LyN version (data version : %d, max supported : %d). \n", 0, r31, 1);
            return 0;
        }
    } else {
        e->v4 = (unsigned short)v;
    }
    *((unsigned char*)e + 6) = (unsigned char)fn_8002C964(&cur, 2, 0);
    *((unsigned char*)e + 7) = (unsigned char)fn_8002C964(&cur, 2, 0);
    if (e->flags2 & 2) {
        e->v8 = 0;
        return (char*)cur;
    }
    switch (e->v4) {
    case 1:
        cur = (unsigned long*)fn_8018AF20(lt, e, cur);
        break;
    case 2:
        cur = (unsigned long*)CameraOrderEvent_pu32_Load(lt, e, cur);
        break;
    }
    return (char*)cur;
}

// Camera interp event load: 0x24-byte curve payload {float f0,f4,f8,fC; vec3 v10; float f1C; curve20}, then the
// optional control-point / time-key / buffer tails selected by the event flags.
// The curve record is re-read through the payload at each use (the target keeps no local for it).
// NONMATCHING: 90.4% logic verified block by block; register allocation of the cursor, count and loop index and the time-key store order differ
inline EVE_CurveRec* EVE_CurveOfP(char* p) { return (EVE_CurveRec*)*(void**)(p + 0x20); }
extern "C" char* fn_8018AF20(EVE_tt_ListTracks* lt, EVE_tt_CameraEvent* e, unsigned long* cur) {
    char* p = (char*)fn_8001CBD8(lbl_804A807C, 0x24);
    e->v8 = (unsigned long)p;
    memset(p, 0, 0x24);
    unsigned long spC = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long r28 = spC;
    if (spC == 0xffffffff) {
        r28 = fn_8002CCDC(&cur, 2, 0, 0);
        if (r28 > 2) {
            fn_80083024("[EVE]FAT5502: Can't load camera info for trl $k%x, too recent for this LyN version (data version : %d, max supported : %d). \n", 0, r28, 2);
            return 0;
        }
        fn_8002D0AC(p, &cur, 2, 0);
    } else {
        *(float*)p = *(float*)&spC;
        *(float*)(p + 4) = fn_8002CE54(&cur, 2, 0);
        *(float*)(p + 8) = fn_8002CE54(&cur, 2, 0);
        *(float*)(p + 0xc) = fn_8002CE54(&cur, 2, 0);
    }
    fn_8002CE84(p + 0x10, &cur, 2, 0);
    *(float*)(p + 0x1c) = fn_8002CE54(&cur, 2, 0);
    *(void**)(p + 0x20) = 0;
    if (e->flags2 & 0x80a0) {
        *(void**)(p + 0x20) = fn_8001CBD8(lbl_804A807C, 0x14);
        memset(EVE_CurveOfP(p), 0, 0x14);
        if (((EVE_LT*)lt)->u14 >= 5) {
            EVE_CurveOfP(p)->u0 = fn_8002CCDC(&cur, 2, 0, 0);
        }
        if (e->flags2 & 0x20) {
            if (((EVE_LT*)lt)->u14 >= 9) {
                EVE_CurveOfP(p)->u10 = (EVE_tt_CtrlPts*)EVE::pt_LoadControlPoints(&cur);
            } else {
                EVE_CurveOfP(p)->u10 = (EVE_tt_CtrlPts*)fn_8001CBD8(lbl_804A807C, 0xc);
                if (((EVE_LT*)lt)->u14 >= 5) {
                    EVE_CurveOfP(p)->u10->numPts = fn_8002CCDC(&cur, 2, 0, 0);
                } else {
                    EVE_CurveOfP(p)->u0 = 0;
                    if (e->flags2 & 0x60) {
                        unsigned long n = 0;
                        if (e->flags2 & 0x20) {
                            EVE_CurveOfP(p)->u0 |= 1;
                            n = 1;
                        }
                        if (e->flags2 & 0x40) {
                            EVE_CurveOfP(p)->u0 |= 2;
                            n += 1;
                        }
                        e->flags2 = (unsigned short)((unsigned long)(e->flags2 & 0xffffff9f) | 0x20);
                        EVE_CurveOfP(p)->u10->numPts = n;
                    }
                }
                EVE_CurveOfP(p)->u10->pts = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, EVE_CurveOfP(p)->u10->numPts * 0xc);
                unsigned long idx = 0;
                for (unsigned long off = 0; idx < EVE_CurveOfP(p)->u10->numPts; idx++, off += 0xc) {
                    fn_8002CE84((char*)EVE_CurveOfP(p)->u10->pts + off, &cur, 2, 0);
                }
                EVE_CurveOfP(p)->u10->timeKeys = 0;
                if (EVE::u32_GetNumTimeKeys((const EVE_tt_CtrlPts*)EVE_CurveOfP(p)->u10) != 0) {
                    EVE_CurveOfP(p)->u10->timeKeys = (unsigned long*)fn_8001CBD8(lbl_804A807C, 8);
                    *(float*)EVE_CurveOfP(p)->u10->timeKeys = lbl_8054F19C;
                    *((float*)EVE_CurveOfP(p)->u10->timeKeys + 1) = lbl_8054F1A4;
                }
                if ((EVE_CurveOfP(p)->u0 & 3) == 3) {
                    EVE_CurveOfP(p)->u0 = EVE_CurveOfP(p)->u0 & ~1;
                }
            }
        }
        if (e->flags2 & 0x8000) {
            if (r28 >= 2) {
                EVE_CurveOfP(p)->u4 = fn_8002CCDC(&cur, 2, 0, 0);
                EVE_CurveOfP(p)->u8 = fn_8002CCDC(&cur, 2, 0, 0);
            } else {
                if (r28 == 1) {
                    r28 = fn_8002CCDC(&cur, 2, 0, 0);
                } else {
                    r28 = 0;
                }
                EVE_CurveOfP(p)->u4 = fn_8002CCDC(&cur, 2, 0, 0);
                if (r28 != 0) {
                    EVE_CurveOfP(p)->u8 = (unsigned short)fn_8002CCDC(&cur, 2, 0, 0);
                    EVE_CurveOfP(p)->u8 |= 0x80000000;
                } else {
                    EVE_CurveOfP(p)->u8 = 0;
                }
            }
        }
    }
    if (e->flags2 & 0x100) {
        void* buf = MTH_CurveLoadBuffer__FPPUl(&cur);
        if (e->flags2 & 0x80a0) {
            EVE_CurveOfP(p)->uC = buf;
        } else {
            *(void**)(p + 0x20) = buf;
        }
    }
    return (char*)cur;
}

// Camera order load: payload of 2 words (kind, created object); the object loads its own data (vtable slot 3).
// NONMATCHING: 99.8% format-string literal is a local copy (target uses the shared lbl_80428288)
// The cursor parameter itself is address-taken (it lives on the stack), so it is read through &cur.
char* EVE::CameraOrderEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_CameraEvent* e, unsigned long* cur) {
    unsigned long* payload = (unsigned long*)fn_8001CBD8(lbl_804A807C, 8);
    e->v8 = (unsigned long)payload;
    unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
    if (v == 0xffffffff) {
        long v2 = fn_8002CCDC(&cur, 2, 0, 0);
        if ((unsigned long)v2 > 1) {
            fn_80083024("[EVE]FAT5502: Can't load camera info for trl $k%x, too recent for this LyN version (data version : %d, max supported : %d). 
", 0, v2, 1);
            return 0;
        }
        payload[0] = fn_8002CCDC(&cur, 2, 0, 0);
    } else {
        payload[0] = v;
    }
    payload[1] = (unsigned long)CameraOrderEvent_CreateOrder(payload[0]);
    if (payload[1] != 0) {
        cur = (unsigned long*)((EVE_Virt*)payload[1])->f3(cur);
    }
    return (char*)cur;
}

// Resolve every item of a track: kind 1 = camera interp, kind 2 = virtual slot 4 on the payload object.
// NONMATCHING: 96.2% loop register allocation
void EVE::ResolveEventTrl_camera(EVE_tt_ListTracks* lt, EVE_tt_Track* tr) {
    EVE_tt_CameraEvent* e = (EVE_tt_CameraEvent*)tr->items;
    for (unsigned long i = 0; i < tr->count8; i++) {
        if (!(e->flags2 & 2)) {
            switch (e->v4) {
            case 1:
                CameraInterpEvent_Resolve(tr, e, 0);
                break;
            case 2: {
                EVE_Virt* obj = (EVE_Virt*)((EVE_CamOrderPayload*)e->v8)->obj4;
                obj->f4(0);
                break;
            }
            }
        }
        e++;
    }
}

// Resolve one camera interp event (flag 0x8000) through the loader.
void EVE::CameraInterpEvent_Resolve(EVE_tt_Track* tr, EVE_tt_CameraEvent* e, unsigned long ul) {
    if (!(e->flags2 & 0x8000)) {
        return;
    }
    EVE_CamInterpPayload* p = (EVE_CamInterpPayload*)e->v8;
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (unsigned long*)((char*)p->curve20 + 4), ul, 0);
}

// Curve record of a camera interp payload (re-read from the event at each use, as the target does).
inline char* EVE_CamCurve(EVE_tt_CameraEvent* e) { return (char*)((EVE_CamInterpPayload*)e->v8)->curve20; }

// Object matrix of a camera event: the object's matrix when it has one, else the identity (fn_80085184).
void EVE::GetEventObjMatrix_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* e,
                                   MTH_tt_TrMatrix* out) {
    if (e->v4 != 1) {
        return;
    }
    if (e->flags2 & 0x8000) {
        unsigned long r29 = 0;
        if (*(unsigned long*)(EVE_CamCurve(e) + 8) & 0x80000000) {
            char* rec = (char*)fn_80076DE4(lbl_8054DD84, (char*)*(unsigned long*)(EVE_CamCurve(e) + 4) + 0x2c, 6, 0);
            if (rec != 0) {
                unsigned long index = (unsigned short)*(unsigned long*)(EVE_CamCurve(e) + 8);
                if (index >= *(unsigned short*)(rec + 0x4c)) {
                    r29 = 0;
                } else {
                    r29 = ((unsigned long*)*(char**)(rec + 0x50))[index];
                }
            }
        }
        if (r29 == 0) {
            r29 = *(unsigned long*)(EVE_CamCurve(e) + 4);
        }
        if (r29 != 0) {
            void* m = fn_8006D108((void*)r29, 1, 1);
            if ((void*)out != m) {
                memcpy(out, m, 0x90);
            }
        } else {
            fn_80085184(out);
        }
        return;
    }
    if (tr->flagsA & 0x8000) {
        void* m = ((OBJ*)*(void**)lp)->pt_GetMatrixInit();
        if ((void*)out != m) {
            memcpy(out, m, 0x90);
        }
    } else {
        fn_80085184(out);
    }
}

// Next item index of a track (wraps to 0 at the end), item lookup through fn_80196688.
char* EVE::pt_GetNextEvent_camera(EVE_tt_Track* tr, EVE_tt_Param* p) {
    unsigned short idx = *(unsigned short*)((char*)p + 4);
    if ((long)idx < (long)tr->count8 - 2) {
        return fn_80196688(tr, (unsigned short)(idx + 1));
    }
    return fn_80196688(tr, 0);
}

// Position of the next camera event relative to its object matrix (uses the matrix of each side when flagged).
// NONMATCHING: 93.1% stack temporaries and copy order differ
long EVE::b_GetNextEventPos_camera(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_CameraEvent* e1,
                                   EVE_tt_CameraEvent* e2, MTH_tt_TrMatrix* mtx, MTH_tt_Vector3* out) {
    if (e2->v4 != 1) {
        return 0;
    }
    if (e1->flags2 & 0x8000) {
        if (e2->flags2 & 0x8000) {
            MTH_tt_TrMatrix m1, m2, m3;
            MTH_TrMatrixInvert(&m1, mtx);
            GetEventObjMatrix_camera(lp, tr, p, e2, &m2);
            MTH_TrMatrixMul(&m3, &m2, &m1);
            MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)&m3,
                                      (const MTH_tt_Vector3*)((char*)((EVE_CamInterpPayload*)e2->v8) + 0x10));
            MTH_Vec3AddEqual(out, (const MTH_tt_Vector3*)((char*)&m3 + 0x80));
            return 1;
        }
        MTH_tt_TrMatrix m1;
        MTH_TrMatrixInvert(&m1, mtx);
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)&m1,
                                  (const MTH_tt_Vector3*)((char*)((EVE_CamInterpPayload*)e2->v8) + 0x10));
        MTH_Vec3AddEqual(out, (const MTH_tt_Vector3*)((char*)&m1 + 0x80));
        return 1;
    }
    if (e2->flags2 & 0x8000) {
        MTH_tt_TrMatrix m2;
        GetEventObjMatrix_camera(lp, tr, p, e2, &m2);
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)&m2,
                                  (const MTH_tt_Vector3*)((char*)((EVE_CamInterpPayload*)e2->v8) + 0x10));
        MTH_Vec3AddEqual(out, (const MTH_tt_Vector3*)((char*)&m2 + 0x80));
        return 1;
    }
    MTH_M_VecCopy(out, (const MTH_tt_Vector3*)((char*)((EVE_CamInterpPayload*)e2->v8) + 0x10));
    return 1;
}
