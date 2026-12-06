// Script API / event (EVE) track setup, time cursor, sync and play helpers, packet D0527, 0x80187408-0x80189F50.
#include "LyN/lyn.h"

struct EVE_tt_Param {                  // stride 0x1C
    float f00;
    unsigned short u4;
    unsigned short u6;
    OBJ* obj8;                         // +0x08
    void* c0c;                         // +0x0C
    char pad10[4];
    void* p14;                         // +0x14
    float f18;                         // +0x18
};
struct EVE_tt_Track {                  // stride 0x20
    char* items;                       // +0x00 item array (stride 0x20 per item)
    char pad04[4];
    unsigned short count8;             // +0x08
    unsigned short flagsA;             // +0x0A
    unsigned char kindC;               // +0x0C
    char pad0d[3];
    unsigned long w10;                 // +0x10
    unsigned long u14;                 // +0x14
    unsigned long u18;                 // +0x18 bit 31 = skip on load
    unsigned short u1c;                // +0x1C
    char pad1e[2];
};
struct EVE_tt_ListTracks {
    EVE_tt_Track* tracks;              // +0x00
    unsigned long count;               // +0x04
    unsigned long flags8;              // +0x08
    unsigned char kindC;               // +0x0C
};
struct EVE_tt_ListParams {
    void* o00;                         // +0x00 (an OBJ pointer for the animation events)
    unsigned long flags4;              // +0x04
    OBJ* obj8;                         // +0x08
    EVE_tt_Param* params;              // +0x0C
    unsigned long u10;                 // +0x10
    float f14;                         // +0x14
    float f18;                         // +0x18 list time
    char pad1c[4];
    unsigned long u20;                 // +0x20
};
struct OBJ {
    void ReinitTranslation();
    void ReinitRotation();
    void ReinitScale();
};
struct MTH_tt_TrMatrix { char pad[0x90]; };
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
struct EVE_Snd {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
};
struct EVE_tt_CtrlPts { unsigned long numPts; float* p4; float* p8; };
struct EVE_tt_BaseEvent;
struct EVE {
    static void AllTracksBeforePlay(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp);
    static void OneTrackBeforePlay(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p);
    static void AnimSnapEvent_BeforePlay(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void SnapEvent_BeforePlay(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void DestroyControlPoints(EVE_tt_CtrlPts* c);
    static EVE_tt_CtrlPts* pt_LoadControlPoints(unsigned long** cur);
    static unsigned long u32_GetNumTimeKeys(const EVE_tt_CtrlPts* c);
    static unsigned long u32_GetNumSegments(const EVE_tt_CtrlPts* c);
    static unsigned long u32_GetSegmentAt(const EVE_tt_CtrlPts* c, float t, float* localT);
    static void SyncWithSoundTrack(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t);
    static void PlayTrlIK(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp);
    static void InterpEvent_b_ComputeIK(OBJ* o, unsigned long a, unsigned long b);
    static void SetCurTimeTrl(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t, unsigned long a,
                              unsigned long b, unsigned long c, unsigned long d, unsigned long e);
    static void PlayTreEvts(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t);
    static void ScriptEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void ValueEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void CameraEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void RotationEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p,
                                   MTH_tt_TrMatrix* m);
    static void ScaleEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p,
                                MTH_tt_TrMatrix* m);
    static void MorphingEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp,
                                   EVE_tt_Param* p);
    static void ActionEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p, float t);
    static void AnimSnapEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, EVE_tt_ListParams* lp,
                                   EVE_tt_Param* p, float t);
    static void AnimationEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp,
                                    EVE_tt_Param* p, OBJ* o, float t);
    static void DialogEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, EVE_tt_ListParams* lp,
                                 EVE_tt_Param* p, float t);
};

extern "C" void fn_801972F8(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_Param* p);
extern "C" void fn_801972C4(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long i);
extern "C" void fn_80196F4C(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long i, float t,
                            unsigned long d, long flag);
extern "C" char* fn_80196688(EVE_tt_Track* tr, unsigned short idx);
extern "C" unsigned long fn_8018A448(const void* tr, const void* item);
extern "C" float fn_80187828(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, float t,
                             long flag);
extern "C" void* fn_800852EC(void* a, unsigned long idx);
extern "C" void* fn_8006D108(void* obj, long a, long b);
extern "C" void fn_8003A818(float* out, const void* src);
extern "C" float fn_80016250(float x);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* v, const MTH_tt_Matrix44* b);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* m);
void MTH_Matrix44Mul33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80189704(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, MTH_tt_TrMatrix* out);
extern "C" float fn_80188E6C(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned char kind, void* skl,
                             MTH_tt_TrMatrix* in, float t);
extern "C" void* fn_801A5CD4();
extern "C" void fn_801A5DCC(void* a, void* b, unsigned long c, float d);
extern "C" void fn_801893B4(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned char kind, float t);
extern unsigned long lbl_8054DF88;
extern "C" long fn_801C828C(void* snd, void* obj);
extern "C" float fn_80196C68(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long idx);
extern "C" float fn_80196B88(EVE_tt_ListTracks* lt, unsigned long idx);
extern float lbl_8054DBC4;
extern "C" unsigned long fn_80088C34(EVE_tt_Track* tr, char* ev);
extern void* lbl_8054E004;             // sound manager

extern unsigned long lbl_8054DF80;
extern float lbl_8054DF84;
extern float lbl_8054F060;             // 0.0f
extern float lbl_8054F238;             // 1e-4 (epsilon)
extern float lbl_8054F078;             // 1.0f
extern float lbl_8054F078;             // 1.0f
extern char lbl_804A807C[0x480];       // K3D heap
extern "C" void fn_801B0B20(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_Param* p);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, long type, long a, long b);
extern "C" float fn_8002CE84(float* dst, unsigned long** cur, long type, long mode);
extern "C" void fn_8002DA90(float* dst, unsigned long** cur, unsigned long n, long type, long mode);
void* memset(void* p, int c, unsigned long n);

// ---- 80187408 ----
// Resets every track and parameter pair of a list (one call per track, stride 0x20 / 0x1C).
extern "C" void fn_80187408(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp) {
    for (unsigned long i = 0; i < lt->count; i++) {
        fn_801972F8(lt, lt->tracks + i, lp->params + i);
    }
}

// ---- 80187474 ----
// NONMATCHING: 98% branch layout of the time select and constant loads differ
void EVE::SetCurTimeTrl(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t, unsigned long a,
                        unsigned long b, unsigned long c, unsigned long d, unsigned long e) {
    if (lt == 0) return;
    if (lp == 0) return;
    lp->flags4 |= 4;
    float f;
    if (a != 0) {
        f = 0.0f;
    } else if (c != 0) {
        f = (float)(c - 1) / (float)lt->kindC;
    } else {
        f = t;
    }
    if (lp->params == 0) return;
    for (unsigned long i = 0; i < lt->count; i++) {
        EVE_tt_Param* p = lp->params + i;
        p->u6 |= 1;
        if (b != 0) {
            fn_801972C4(lt, lp, i);
        } else {
            fn_80196F4C(lt, lp, i, f, d, (e != 0 || c != 0));
        }
    }
}

// ---- 801875CC ----
extern "C" void fn_801875CC(EVE_tt_Track* tr, EVE_tt_Param* p) {
    OBJ* o = p->obj8;
    if (o == 0) return;
    switch (tr->kindC) {
    case 2:
        o->ReinitTranslation();
        break;
    case 3:
        o->ReinitRotation();
        break;
    case 4:
        o->ReinitScale();
        break;
    }
}

extern "C" unsigned long fn_80188144(EVE_tt_Track* tr, unsigned long idx);

// ---- 80187614 ----
// Advances a track cursor over the entries whose time is still reached; returns 0 at the end of the track.
// NONMATCHING: 87% register allocation of the float temporaries and a dead compare in the target
extern "C" long fn_80187614(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, char* item, EVE_tt_Param* p, EVE_tt_Param* st) {
    item = (item != 0) ? item : fn_80196688(tr, st->u4);
    float f28 = p->f18 + (st->f00 + (float)(unsigned short)fn_8018A448(tr, item) / (float)lt->kindC);
    float f31 = -st->f00;
    float f27 = lbl_8054F060;
    char* prev = 0;
    float f30 = lbl_8054F238;
    unsigned short idx = st->u4;
    while (idx < tr->count8) {
        char* cur = fn_80196688(tr, idx);
        float v = (float)(unsigned short)fn_8018A448(tr, cur) / (float)lt->kindC;
        if (!(f28 > v - f30)) {
            break;
        }
        if (prev != 0) {
            f31 += v - f27;
        }
        f27 = v;
        prev = cur;
        idx++;
    }
    p->f18 = p->f18 - f31;
    if (p->f18 < lbl_8054F238) {
        p->f18 = lbl_8054F060;
    }
    if (idx == tr->count8) {
        return 0;
    }
    st->u4 = idx - 1;
    st->f00 = lbl_8054F060;
    st->u6 &= ~4;
    return 1;
}

// ---- 80187828 ----
// Plays the events of one track entry at time t: updates the entry cursor (p->f00 / p->u4 / p->u6 / p->f18),
// the list time (lp->f14 / lp->f18) and dispatches on the track kind (switch on tr->kindC). Loops while the
// entry is still flagged (p->u6 bit 2). Returns the list time lp->f18.
// NONMATCHING: 0% goto-form translation written block by block from the asm; the compiler layout differs
extern "C" void fn_80193F10(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p);
extern "C" void fn_80191294(void* a, void* it, void* b, EVE_tt_Param* p);
extern "C" void fn_80192A80(EVE_tt_Track* tr, void* ev, void* ctx, EVE_tt_Param* p, const MTH_tt_TrMatrix* m);
extern "C" void fn_8018A90C(void* a, void* b, void* c, void* d);
extern "C" void fn_8019277C(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, void* ev, void* lp, EVE_tt_Param* p, void* o);
extern "C" void fn_801982C0(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned long idx, EVE_tt_ListParams* lp,
                            EVE_tt_Param* p, float time);
extern "C" void fn_801B0A78(void* unused, EVE_tt_Track* tr, unsigned short idx);
extern float lbl_8054DF8C;             // current local time of the entry (ratio of the segment)
extern "C" unsigned short fn_801880C8(EVE_tt_Track* tr, unsigned short idx);

extern "C" float fn_80187828(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, float t,
                             long flag) {
    (void)flag;
    long r25 = 0;
    unsigned short dt = 0;
    char* ev = 0;
    void* o00 = lp->o00;
    long nz = !(t < -0.0001f);
    float f30 = 0.0f;
    float ratio = 0.0f;
    unsigned short fl = 0;
    float lpf = 0.0f;
    float f2 = 0.0f;
    char* ev3 = 0;
    char* ev4 = 0;
    char* ev5 = 0;
    unsigned short val = 0;
    unsigned short dd = 0;
    float rr = 0.0f;
    OBJ* o = 0;
    unsigned long idx = 0;

L0:
    o = p->obj8;
    lp->f18 = t;
    if (o == 0) goto L1;
    if (!(*(unsigned long*)((char*)o + 0x18) & 0x20000000)) goto L1;
    if (!(tr->w10 & 1)) goto L1;
    fn_80193F10(lt, lp, tr, p);
L1:
    if (!(t > lbl_8054F060)) goto L2;
    if ((int)p->u4 != (int)tr->count8 - 1) goto L2;
    if (!(tr->flagsA & 0x200)) goto EXIT;
    if (lp->u20 == 0) goto L4;
    if (lbl_8054DBC4 != lbl_8054F060) goto L4;
    idx = (unsigned long)(tr - lt->tracks);
    if (lp->u20 - 1 == idx) goto L4;
    goto EXIT;
L4:
    p->u4 = 0;
    p->u6 &= ~4;
    p->f00 = lbl_8054F060;
L2:
    if ((int)p->u4 >= (int)tr->count8 - 2) goto L5;
    if (!(p->u6 & 4)) goto L5;
    if (fn_801880C8(tr, p->u4) != 0) goto L5;
    p->u4 = p->u4 + 1;
    goto L2;
L5:
    p->u6 &= ~2;
    ev = fn_80196688(tr, p->u4);
    if (nz == 0) goto L7;
    if ((int)p->u4 != (int)tr->count8 - 1) goto L7;
    p->f18 = lbl_8054F060;
    r25 = 1;
    dt = 0;
    goto L8;
L7:
    r25 = 0;
    ev3 = fn_80196688(tr, (unsigned short)(p->u4 + 1));
    if (ev3 == 0) {
        dt = 0;
    } else {
        dt = (unsigned short)(*(unsigned short*)ev3 - *(unsigned short*)ev);
    }
L9:
    p->f18 = (float)dt / (float)lt->kindC;
L8:
    lpf = lp->f18;
    f30 = p->f00;
    lp->f14 = t - lp->f18;
    f2 = f30 + lp->f18;
    if (!(f2 > p->f18 - lbl_8054F238)) goto L10;
    lp->f18 = lpf - (p->f18 - p->f00);
    if (lp->f18 < lbl_8054F238) lp->f18 = lbl_8054F060;
    p->f00 = p->f18;
    goto L11;
L10:
    if (!(f2 < lbl_8054F060)) goto L12;
    lp->f18 = lpf + p->f00;
    if (fn_80016250(lp->f18) < lbl_8054F238) lp->f18 = lbl_8054F060;
    p->f00 = lbl_8054F060;
    goto L11;
L12:
    p->f00 = p->f00 + lpf;
    lp->f18 = lbl_8054F060;
L11:
    ratio = p->f00 - f30;
    if (p->f18 != lbl_8054F060) ratio = ratio / p->f18;
    lbl_8054DF8C = ratio;
    if (ev != 0) {
        fl = *(unsigned short*)(ev + 2);
    } else {
        fl = 2;
    }
    if (r25 != 0 && tr->kindC != 0x0a) goto D88;
    if (fl & 0x2) goto D88;
    if (fl & 0x4) goto D88;
    if ((fl & 0x8) && (p->u6 & 4)) goto D88;
    o = p->obj8;
    if (o != 0 && *(void**)o == 0) goto D88;
    if (tr->kindC > 0x16) goto D7C;
    switch (tr->kindC) {
    case 2:
        fn_80192A80(tr, ev, lp, p, 0);
        break;
    case 3:
        EVE::RotationEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p, 0);
        break;
    case 4:
        EVE::ScaleEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p, 0);
        break;
    case 5:
        EVE::MorphingEvent_Play(lt, tr, (EVE_tt_BaseEvent*)ev, lp, p);
        break;
    case 12:
        EVE::CameraEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p);
        break;
    case 15:
        fn_8018A90C(tr, ev, lp, p);
        break;
    case 16:
        EVE::AnimSnapEvent_Play(lt, tr, p->u4, lp, p, t);
        break;
    case 10:
        fn_80191294(tr, ev, lp, p);
        break;
    case 1:
        EVE::ScriptEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p);
        break;
    case 7:
    case 8:
    case 9:
        EVE::ValueEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p);
        break;
    case 13:
        EVE::ActionEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p, t);
        break;
    case 17:
        rr = ratio;
        EVE::AnimationEvent_Play(lt, tr, (EVE_tt_BaseEvent*)ev, lp, p, (OBJ*)o00, t);
        lbl_8054DF8C = rr;
        break;
    case 19:
        rr = ratio;
        fn_8019277C(lt, tr, ev, lp, p, o00);
        lbl_8054DF8C = rr;
        break;
    case 20:
        fn_801982C0(lt, tr, p->u4, lp, p, t);
        break;
    case 21:
        EVE::DialogEvent_Play(lt, tr, p->u4, lp, p, t);
        break;
    case 22:
        fn_801B0A78(lt, tr, p->u4);
        break;
    default:
        break;
    }
D7C:
    p->u6 |= 4;
D88:
    if (p->u6 & 2) goto L0;
    if (fn_80016250(lp->f18) < lbl_8054F238) lp->f18 = lbl_8054F060;
    if (lbl_8054F060 != t) goto DC8;
    if ((float)dt > lbl_8054F238) goto EXIT;
DC8:
    if (nz == 0) goto DF0;
    if (lbl_8054F060 != lp->f18) goto DF0;
    if (p->f00 < p->f18 - lbl_8054F238) goto EXIT;
DF0:
    if (nz != 0) goto E10;
    if (lbl_8054F060 != lp->f18) goto E10;
    if (p->f00 > lbl_8054F238) goto EXIT;
E10:
    if (nz == 0) goto F60;
    if ((int)p->u4 < (int)tr->count8 - 2) goto EF4;
    if (!(tr->flagsA & 0x200)) goto ED8;
    ev3 = fn_80196688(tr, (unsigned short)(tr->count8 - 1));
    val = (unsigned short)fn_8018A448(tr, ev3);
    if (val != 0) goto E80;
    p->f00 = p->f18;
    p->u6 &= ~1;
    goto EXIT;
E80:
    if (lp->u20 == 0) goto EC0;
    if (lbl_8054DBC4 != lbl_8054F060) goto EC0;
    idx = (unsigned long)(tr - lt->tracks);
    if (lp->u20 - 1 == idx) goto EC0;
    p->f00 = p->f18;
    goto EXIT;
EC0:
    p->u4 = 0;
    p->u6 &= ~4;
    goto F40;
ED8:
    p->u6 &= ~1;
    p->f00 = p->f18;
    goto EXIT;
EF4:
    p->u4 = p->u4 + 1;
    ev4 = fn_80196688(tr, p->u4);
    if (dt != 0) goto F30;
    if (!(*(unsigned short*)(ev4 + 2) & 2)) goto F30;
    p->u6 |= 4;
    goto F40;
F30:
    p->u6 &= ~4;
F40:
    {
        float a1 = p->f00;
        float a0 = p->f18;
        p->f00 = lbl_8054F060;
        if (fn_80016250(a0 - a1) < lbl_8054F238) goto L2;
    }
    goto F50;
DB:
    dd = (unsigned short)fn_801880C8(tr, p->u4);
    p->f00 = (float)dd / (float)lt->kindC;
F50:
    if (lp->f18 != lbl_8054F060) goto L2;
    if (!((float)dt > lbl_8054F238)) goto L2;
    goto EXIT;
F60:
    if (p->u4 != 0) goto F8004;
    if (!(tr->flagsA & 0x200)) goto FE8;
    ev5 = fn_80196688(tr, (unsigned short)(tr->count8 - 1));
    val = (unsigned short)fn_8018A448(tr, ev5);
    if (val != 0) goto FC4;
    p->f00 = p->f18;
    p->u6 &= ~1;
    goto EXIT;
FC4:
    p->u4 = (unsigned short)(tr->count8 - 2);
    p->u6 &= ~4;
    goto DB;
FE8:
    p->f00 = lbl_8054F060;
    p->u6 &= ~1;
    goto EXIT;
F8004:
    p->u4 = p->u4 - 1;
    p->u6 &= ~4;
    goto DB;
EXIT:
    return lp->f18;
}

// ---- 801880C8 ----
// Difference between the values of entry idx and idx + 1 (0 for the last entry).
// NONMATCHING: 93% index clear and idx+1 scheduling differ
extern "C" unsigned short fn_801880C8(EVE_tt_Track* tr, unsigned short idx) {
    if (tr->items == 0) return 0;
    if ((long)idx == (long)tr->count8 - 1) return 0;
    unsigned long a = fn_80188144(tr, idx);
    unsigned long b = fn_80188144(tr, (unsigned short)(idx + 1));
    return (unsigned short)(b - a);
}

// ---- 80188144 ----
// Defined after its caller fn_801880C8 (not inlined into it; see guide pitfalls).
// Item value of track entry idx (0xFFFF when the item is missing).
extern "C" unsigned long fn_80188144(EVE_tt_Track* tr, unsigned long idx) {
    if (tr->items == 0) return 0;
    char* it = fn_80196688(tr, (unsigned short)idx);
    if (it != 0) return fn_8018A448(tr, it);
    return 0xFFFF;
}

// ---- 80188828 ----
extern "C" void fn_80188828(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t) {
    lbl_8054DF80 = 1;
    lbl_8054DF84 = t;
    EVE::PlayTreEvts(lt, lp, t);
    lbl_8054DF84 = lbl_8054F060;
    lbl_8054DF80 = 0;
}

// ---- 80188864 ----
// Snaps every sound-synced track to the sound clock; the first track that still needs its playback time
// starts fn_80187828 and ends the scan.
// NONMATCHING: 95% block layout of the sound-marker branch
void EVE::SyncWithSoundTrack(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t) {
    lp->u20 = 0;
    for (unsigned long i = 0; i < lt->count; i++) {
        EVE_tt_Track* tr = lt->tracks + i;
        EVE_tt_Param* p = lp->params + i;
        if (tr->flagsA & 0x1000) continue;
        if (!(p->u6 & 1)) continue;
        if (tr->count8 == 0) continue;
        if (tr->kindC != 0x0A) continue;
        if (p->u6 & 2) {
            void** q = (void**)p->p14;
            if (q == 0) continue;
            void* o = *q;
            if (o != 0) {
                if (fn_801C828C(lbl_8054E004, o) != 0) {
                    *(unsigned long*)((char*)o + 8) |= 0x10000000;
                    ((EVE_Snd*)o)->f6();
                }
            }
            *q = 0;
        } else {
            lp->u20 = i + 1;
            fn_80187828(lt, lp, tr, p, t, 0);
            return;
        }
    }
}

// ---- 8018899C ----
// NONMATCHING: 98% register allocation of the list and loop variables
void EVE::PlayTreEvts(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t) {
    SyncWithSoundTrack(lt, lp, t);
    if (lt->flags8 & 0x100) {
        AllTracksBeforePlay(lt, lp);
    }
    for (unsigned long i = 0; i < lt->count; i++) {
        EVE_tt_Track* tr = lt->tracks + i;
        EVE_tt_Param* p = lp->params + i;
        if (tr->count8 < 2) continue;
        if (tr->flagsA & 0x1000) continue;
        if (!(p->u6 & 1)) continue;
        if (p->obj8 == 0) continue;
        if (lp->u20 != 0 && i == lp->u20 - 1) continue;
        if (lp->u20 != 0 && lbl_8054DBC4 == 0.0f) {
            float f30 = fn_80196C68(lt, lp, lp->u20 - 1);
            float f29 = fn_80196C68(lt, lp, i);
            if (f30 - f29 < 0.0f) {
                if (f29 >= fn_80196B88(lt, i)) {
                    f29 = 0.0f;
                    fn_80196F4C(lt, lp, i, f29, 1, 0);
                }
            }
            fn_80187828(lt, lp, tr, p, f30 - f29, 0);
        } else {
            fn_80187828(lt, lp, tr, p, t, 0);
        }
    }
    lp->flags4 &= ~4UL;
}

// ---- 80188B98 ----
// NONMATCHING: 99% register allocation of the loop variables
void EVE::PlayTrlIK(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp) {
    if (lp->u10 == 0) return;
    lp->u10 = 0;
    for (unsigned long i = 0; i < lt->count; i++) {
        EVE_tt_Param* p = lp->params + i;
        EVE_tt_Track* tr = lt->tracks + i;
        long k = tr->kindC;
        if (k == 2) {
            char* ev = fn_80196688(tr, p->u4);
            unsigned long f = (unsigned short)fn_80088C34(tr, ev);
            if (f & 0x4200) {
                InterpEvent_b_ComputeIK(p->obj8, 1, 0);
            }
        }
    }
}

// ---- 80188C50 ----
// f32_PlayTrlAni: plays the animation tracks of a list; returns the value of the last track evaluated.
// NONMATCHING: 93% register allocation and float scheduling
extern "C" float fn_80188C50(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t, unsigned char flags, void* skl,
                             MTH_tt_TrMatrix* out, MTH_tt_TrMatrix* in) {
    if (lt->count == 0) return lbl_8054F060;
    void* sub = 0;
    MTH_tt_TrMatrix m98;
    MTH_tt_TrMatrix m8;
    if (skl != 0 && out != 0 && !(lt->flags8 & 0x10)) {
        sub = fn_800852EC(skl, 0);
    }
    if (out != 0 && !(lt->flags8 & 0x10)) {
        fn_80189704(lt, lp, &m98);
    }
    unsigned long saved = lbl_8054DF80;
    lbl_8054DF80 = 1;
    float r;
    unsigned long lt24 = *(unsigned long*)((char*)lt + 0x24);
    if (skl != 0 && lt24 != 0 && *(unsigned long*)(*(char**)((char*)skl + 0x20) + 0x1C) != 0) {
        r = fn_80188E6C(lt, lp, flags | 2, skl, in, t);
        if ((flags & 2) == 0) {
            float t30 = fn_80196C68(lt, lp, 0);
            void* a = fn_801A5CD4();
            fn_801A5DCC(a, skl, lt24, t30);
        }
    } else {
        r = fn_80188E6C(lt, lp, flags, skl, in, t);
        if (lbl_8054DF88 == 0) {
            EVE::PlayTrlIK(lt, lp);
        }
    }
    fn_801893B4(lt, lp, flags, t);
    lbl_8054DF80 = saved;
    if (sub != 0) {
        MTH_TrMatrixInvert(&m8, &m98);
        char* s8 = *(char**)((char*)sub + 8);
        const MTH_tt_TrMatrix* x = 0;
        if (s8 != 0) x = *(const MTH_tt_TrMatrix**)(s8 + 0xC);
        MTH_TrMatrixMul(out, x, &m8);
    }
    lp->flags4 &= ~4UL;
    return r;
}

// ---- 801893B4 ----
// NONMATCHING: 91% unsigned compare form and register allocation
extern "C" void fn_801893B4(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned char kind, float t) {
    for (unsigned long i = 0; i < lt->count; i++) {
        EVE_tt_Track* tr = lt->tracks + i;
        EVE_tt_Param* p = lp->params + i;
        unsigned char k = tr->kindC;
        if ((unsigned short)(k - 2) <= 2) continue;
        if (k == 5) continue;
        if (tr->count8 == 0) continue;
        if (tr->flagsA & 0x1000) continue;
        if (!(p->u6 & 1)) continue;
        if (p->obj8 == 0) continue;
        fn_80187828(lt, lp, tr, p, t, kind);
    }
}

#define EVE_F(p, off) (*(float*)((char*)(p) + (off)))
// ---- 80189494 ----
// Object transform update: copies the object matrix, adds the rotated source translation (doT), sets the rotation
// part from the source 3x3 (doR) and, when the source 3x3 is the identity, swaps in the second 3x3 (doM).
// NONMATCHING: 80% paired-single blocks are written as asm (scheduling and stack temp layout differ)
extern "C" void fn_80189494(MTH_tt_TrMatrix* dst, void* obj, const MTH_tt_TrMatrix* src, long doT, long doR,
                            long doM) {
    MTH_tt_Matrix44 sp;
    void* m0 = fn_8006D108(obj, 1, 1);
    if ((void*)dst != m0) {
        memcpy(dst, m0, 0x90);
    }
    if (doT != 0) {
        register char* m = (char*)fn_8006D108(obj, 1, 1);
        register const char* s = (const char*)src;
        register char* d = (char*)dst;
        MTH_tt_Vector3 o;
        register MTH_tt_Vector3* ot = &o;
        asm {
            psq_l f0, 0x80(s), 0, 0
            psq_l f2, 0x40(m), 0, 0
            psq_l f1, 0x88(s), 1, 0
            ps_muls0 f3, f2, f0
            psq_l f2, 0x50(m), 0, 0
            psq_l f5, 0x58(m), 1, 0
            psq_l f6, 0x80(d), 0, 0
            ps_madds1 f4, f2, f0, f3
            psq_l f2, 0x60(m), 0, 0
            psq_l f7, 0x88(d), 1, 0
            ps_madds0 f3, f2, f1, f4
            psq_l f4, 0x48(m), 1, 0
            ps_merge00 f2, f4, f5
            psq_l f5, 0x68(m), 1, 0
            ps_add f6, f6, f3
            psq_st f3, 0x0(ot), 0, 0
            ps_mul f4, f0, f2
            psq_st f6, 0x80(d), 0, 0
            ps_mul f2, f1, f5
            ps_sum0 f0, f4, f5, f4
            ps_add f0, f2, f0
            psq_st f0, 0x8(ot), 1, 0
            ps_add f0, f7, f0
            psq_st f0, 0x88(d), 1, 0
        }
    }
    if (doR != 0) {
        MTH_Matrix33MulTr(&sp, (const MTH_tt_Matrix44*)((char*)src + 0x40), (const MTH_tt_Vector3*)((char*)src + 0x70),
                          (const MTH_tt_Matrix44*)((char*)fn_8006D108(obj, 1, 1) + 0x40));
        MTH_TrMatrixSetRotation(dst, &sp);
    }
    if (doM != 0) {
        fn_8003A818((float*)&sp, src);
        if (fn_80016250(sp.m[0][0] - lbl_8054F078) < lbl_8054F238 &&
            fn_80016250(sp.m[1][1] - lbl_8054F078) < lbl_8054F238 &&
            fn_80016250(sp.m[2][2] - lbl_8054F078) < lbl_8054F238 &&
            fn_80016250(sp.m[0][1]) < lbl_8054F238 && fn_80016250(sp.m[0][2]) < lbl_8054F238 &&
            fn_80016250(sp.m[1][0]) < lbl_8054F238 && fn_80016250(sp.m[1][2]) < lbl_8054F238 &&
            fn_80016250(sp.m[2][0]) < lbl_8054F238 && fn_80016250(sp.m[2][1]) < lbl_8054F238) {
            unsigned long f = *(unsigned long*)((char*)dst + 0x8C);
            register char* d = (char*)dst;
            asm {
                psq_l f0, 0x40(d), 0, 0
                psq_l f1, 0x48(d), 0, 0
                psq_l f2, 0x50(d), 0, 0
                psq_l f3, 0x58(d), 0, 0
                psq_l f4, 0x60(d), 0, 0
                psq_l f5, 0x68(d), 0, 0
                psq_l f6, 0x70(d), 0, 0
                psq_l f7, 0x78(d), 0, 0
                psq_st f0, 0x0(d), 0, 0
                psq_st f1, 0x8(d), 0, 0
                psq_st f2, 0x10(d), 0, 0
                psq_st f3, 0x18(d), 0, 0
                psq_st f4, 0x20(d), 0, 0
                psq_st f5, 0x28(d), 0, 0
                psq_st f6, 0x30(d), 0, 0
                psq_st f7, 0x38(d), 0, 0
            }
            *(unsigned long*)((char*)dst + 0x8C) = f & ~1UL;
        } else {
            MTH_Matrix44Mul33((MTH_tt_Matrix44*)dst, &sp, (const MTH_tt_Matrix44*)((char*)dst + 0x40));
            *(unsigned long*)((char*)dst + 0x8C) |= 1UL;
        }
    }
}

// ---- 80189BC0 ----
void EVE::AllTracksBeforePlay(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp) {
    for (unsigned long i = 0; i < lt->count; i++) {
        EVE_tt_Track* tr = lt->tracks + i;
        EVE_tt_Param* p = lp->params + i;
        if (tr->count8 != 0 && !(tr->flagsA & 0x1000) && (p->u6 & 1) && p->obj8 != 0) {
            OneTrackBeforePlay(lt, lp, tr, p);
        }
    }
}

// ---- 80189C68 ----
void EVE::OneTrackBeforePlay(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p) {
    switch (tr->kindC) {
    case 0x10:
        AnimSnapEvent_BeforePlay(lt, tr, lp, p);
        break;
    case 0x14:
        SnapEvent_BeforePlay(lt, tr, lp, p);
        break;
    case 0x16:
        fn_801B0B20(lt, tr, lp, p);
        break;
    }
}

// ---- 80189CB4 ----
void EVE::DestroyControlPoints(EVE_tt_CtrlPts* c) {
    fn_800403C4(lbl_804A807C, c->p4);
    fn_800403C4(lbl_804A807C, c->p8);
    c->numPts = 0;
    c->p4 = 0;
    c->p8 = 0;
}

// ---- 80189D08 ----
// NONMATCHING: 99% register allocation of the loop index
EVE_tt_CtrlPts* EVE::pt_LoadControlPoints(unsigned long** cur) {
    EVE_tt_CtrlPts* c = (EVE_tt_CtrlPts*)fn_8001CBD8(lbl_804A807C, 0xC);
    memset(c, 0, 0xC);
    c->numPts = fn_8002CCDC(cur, 2, 0, 0);
    unsigned long nk = u32_GetNumTimeKeys(c);
    c->p4 = (float*)fn_8001CBD8(lbl_804A807C, c->numPts * 0xC);
    for (unsigned long i = 0; i < c->numPts; i++) {
        fn_8002CE84((float*)((char*)c->p4 + i * 0xC), cur, 2, 0);
    }
    if (nk != 0) {
        c->p8 = (float*)fn_8001CBD8(lbl_804A807C, nk * 4);
        fn_8002DA90(c->p8, cur, nk, 2, 0);
    }
    return c;
}

// ---- 80189DF8 ----
unsigned long EVE::u32_GetNumTimeKeys(const EVE_tt_CtrlPts* c) {
    if (c != 0) {
        if (c->numPts > 2) return (c->numPts - 2) / 3;
    }
    return 0;
}

// ---- 80189E24 ----
unsigned long EVE::u32_GetNumSegments(const EVE_tt_CtrlPts* c) {
    if (c != 0) return (c->numPts + 1) / 3;
    return 0;
}

// ---- 80189E48 ----
// Segment index of time t (returns -1 when there is no segment); localT receives the position inside it.
// NONMATCHING: 92% float operand order of the segment time division
unsigned long EVE::u32_GetSegmentAt(const EVE_tt_CtrlPts* c, float t, float* localT) {
    unsigned long n = u32_GetNumSegments(c);
    if (n == 0) return 0xFFFFFFFF;
    unsigned long i = 0;
    while (i < n - 1 && t >= c->p8[i]) {
        i++;
    }
    if (localT != 0) {
        if (n == 1) {
            *localT = t;
        } else if (i == 0) {
            *localT = (t - 0.0f) / c->p8[0];
        } else {
            float t0 = c->p8[i - 1];
            float t1 = (i == n - 1) ? lbl_8054F078 : c->p8[i];
            *localT = (t - t0) / (t1 - t0);
        }
    }
    return i;
}
