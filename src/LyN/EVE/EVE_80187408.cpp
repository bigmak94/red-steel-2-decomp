// Script API / event (EVE) track setup, time cursor, sync and play helpers, packet D0527, 0x80187408-0x80189F50.
#include "LyN/lyn.h"

struct EVE_tt_Param {                  // stride 0x1C
    float f00;
    unsigned short u4;
    unsigned short u6;
    OBJ* obj8;                         // +0x08
    void* c0c;                         // +0x0C
    unsigned long u10;                 // +0x10 skeleton channel
    void* p14;                         // +0x14
    float f18;                         // +0x18
};
struct EVE_tt_Track {                  // stride 0x20
    char* items;                       // +0x00 item array (stride 0x20 per item)
    char pad04[4];
    unsigned short count8;             // +0x08
    unsigned short flagsA;             // +0x0A
    unsigned char kindC;               // +0x0C
    char pad0d;
    unsigned char subE;                // +0x0E
    char pad0f;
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
struct MTH_tt_TrMatrix { char pad[0x90]; };
struct OBJ {
    void HieSetFather(OBJ* f);
    void SetLocalMatrix(const MTH_tt_TrMatrix* m);
    void ReinitTranslation();
    void ReinitRotation();
    void ReinitScale();
};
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
extern "C" void fn_80196F4C(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long i, unsigned long d,
                            long flag, float t);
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
extern "C" void* memset(void* p, int c, unsigned long n);

// ---- 80187408 ----
// Resets every track and parameter pair of a list (one call per track, stride 0x20 / 0x1C).
extern "C" void fn_80187408(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp) {
    for (unsigned long i = 0; i < lt->count; i++) {
        fn_801972F8(lt, lt->tracks + i, lp->params + i);
    }
}

// ---- 80187474 ----
void EVE::SetCurTimeTrl(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t, unsigned long a,
                        unsigned long b, unsigned long c, unsigned long d, unsigned long e) {
    if (lt == 0 || lp == 0) return;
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
#ifdef RS2_NATIVE
            fn_80196F4C(lt, lp, i, d, (e != 0 || c != 0), f);
#else
            // the original loads f1 before the integer arguments here, which needs the float listed fourth
            typedef void (*EVE_FnTimeFirst)(const EVE_tt_ListTracks*, EVE_tt_ListParams*, unsigned long, float, unsigned long, long);
            ((EVE_FnTimeFirst)fn_80196F4C)(lt, lp, i, f, d, (e != 0 || c != 0));
#endif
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

extern "C" unsigned long fn_80188144(EVE_tt_Track* tr, unsigned short idx);

// ---- 80187614 ----
// Advances a track cursor over the entries whose time is still reached; returns 0 at the end of the track.
// The target computes st->f00 + lp->f18 and compares it with 0 without using the result (a dead clamp, kept here).
extern "C" long fn_80187614(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, char* item, EVE_tt_ListParams* lp, EVE_tt_Param* st) {
    float acc;
    float tgt;
    float last;
    char* cur;
    char* prev;
    unsigned short idx;
    item = (item != 0) ? item : fn_80196688(tr, st->u4);
    unsigned long k0 = fn_8018A448(tr, item);
    unsigned char kind = lt->kindC;
    float s = st->f00 + lp->f18;
    if (s < 0.0f) {
        s = 0.0f;
    }
    tgt = lp->f18 + (st->f00 + (float)(unsigned short)k0 / (float)kind);
    acc = -st->f00;
    last = 0.0f;
    prev = 0;
    for (idx = st->u4; idx < tr->count8; idx++) {
        cur = fn_80196688(tr, idx);
        float v = (float)(unsigned short)fn_8018A448(tr, cur) / (float)lt->kindC;
        if (!(tgt > v - 0.0001f)) {
            break;
        }
        if (prev != 0) {
            acc += v - last;
        }
        last = v;
        prev = cur;
    }
    lp->f18 = lp->f18 - acc;
    if (lp->f18 < 0.0001f) {
        lp->f18 = 0.0f;
    }
    if (idx == tr->count8) {
        return 0;
    }
    st->u4 = idx - 1;
    st->f00 = 0.0f;
    st->u6 = st->u6 & ~4;
    return 1;
}

// ---- 80187828 ----
// Plays the events of one track at list time t (forward when t >= -0.0001): updates the key cursor (p->f00 time in
// key / p->u4 key / p->u6 flags / p->f18 key length), the list time (lp->f14 / lp->f18), stores the key ratio in
// lbl_8054DF8C and dispatches on the track kind. Restarts while a callee sets p->u6 bit 1; walks to the next (or
// previous) key while list time remains; loops back to key 0 for looping tracks (flagsA 0x200). Returns lp->f18.
// NONMATCHING: 99.4% logic and layout match; only the float registers of t / the key start time / the 0.0 and
// magic constants are permuted (f29/f30/f27/f28 vs f30/f27/f28/f29); tried: start/saved merged, start declared in the
// loop or last, autoperm (+0)
extern "C" void fn_80193F10(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p);
extern "C" void fn_80191294(void* a, void* it, void* b, EVE_tt_Param* p);
extern "C" void fn_80192A80(EVE_tt_Track* tr, void* ev, void* ctx, EVE_tt_Param* p, const MTH_tt_TrMatrix* m);
extern "C" void fn_8018A90C(void* a, void* b, void* c, void* d);
extern "C" void fn_8019277C(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, void* ev, void* lp, EVE_tt_Param* p, void* o, float t);
extern "C" void fn_801982C0(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned long idx, EVE_tt_ListParams* lp,
                            EVE_tt_Param* p, float time);
extern "C" void fn_801B0A78(void* unused, EVE_tt_Track* tr, unsigned short idx);
extern float lbl_8054DF8C;             // current local time of the entry (ratio of the segment)
extern "C" unsigned short fn_801880C8(EVE_tt_Track* tr, unsigned short idx);

extern "C" float fn_80187828(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, float t,
                             long flag) {
    float start;
    void* o00 = lp->o00;
    char* ev;
    unsigned short dt;
    long last;
    long fwd = !(t < -0.0001f);
    for (;;) {
        OBJ* o = p->obj8;
        lp->f18 = t;
        if (o != 0 && (*(unsigned long*)((char*)o + 0x18) & 0x20000000) && (tr->w10 & 1)) {
            fn_80193F10(lt, lp, tr, p);
        }
        if (t > 0.0f && p->u4 == tr->count8 - 1) {
            if (tr->flagsA & 0x200) {
                if (lp->u20 != 0 && lbl_8054DBC4 == 0.0f && lp->u20 - 1 != tr - lt->tracks) {
                    return lp->f18;
                }
                p->u4 = 0;
                p->u6 = p->u6 & ~4;
                p->f00 = 0.0f;
            } else {
                return lp->f18;
            }
        }
        for (;;) {
            while (p->u4 < tr->count8 - 2 && (p->u6 & 4) && fn_801880C8(tr, p->u4) == 0) {
                p->u4++;
            }
            p->u6 = p->u6 & ~2;
            ev = fn_80196688(tr, p->u4);
            if (fwd != 0 && p->u4 == tr->count8 - 1) {
                p->f18 = 0.0f;
                last = 1;
                dt = 0;
            } else {
                last = 0;
                char* nx = fn_80196688(tr, p->u4 + 1);
                if (nx != 0) {
                    dt = *(unsigned short*)nx - *(unsigned short*)ev;
                } else {
                    dt = 0;
                }
                p->f18 = (float)dt / (float)lt->kindC;
            }
            float cur = lp->f18;
            start = p->f00;
            lp->f14 = t - cur;
            float end = start + cur;
            if (end > p->f18 - 0.0001f) {
                lp->f18 = cur - (p->f18 - p->f00);
                if (lp->f18 < 0.0001f) {
                    lp->f18 = 0.0f;
                }
                p->f00 = p->f18;
            } else if (end < 0.0f) {
                lp->f18 = cur + p->f00;
                if (fn_80016250(lp->f18) < 0.0001f) {
                    lp->f18 = 0.0f;
                }
                p->f00 = 0.0f;
            } else {
                p->f00 = p->f00 + cur;
                lp->f18 = 0.0f;
            }
            float ratio = p->f00 - start;
            if (p->f18 != 0.0f) {
                ratio = ratio / p->f18;
            }
            lbl_8054DF8C = ratio;
            unsigned short fl = (ev != 0) ? *(unsigned short*)(ev + 2) : 2;
            if ((last == 0 || tr->kindC == 0x0A) && !(fl & 2) && !(fl & 4) && !((fl & 8) && (p->u6 & 4)) &&
                !(p->obj8 != 0 && *(void**)p->obj8 == 0)) {
                float saved;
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
                    saved = lbl_8054DF8C;
                    EVE::AnimationEvent_Play(lt, tr, (EVE_tt_BaseEvent*)ev, lp, p, (OBJ*)o00, t);
                    lbl_8054DF8C = saved;
                    break;
                case 19:
                    saved = lbl_8054DF8C;
                    fn_8019277C(lt, tr, ev, lp, p, o00, t);
                    lbl_8054DF8C = saved;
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
                }
                p->u6 |= 4;
            }
            if (p->u6 & 2) break;
            if (fn_80016250(lp->f18) < 0.0001f) {
                lp->f18 = 0.0f;
            }
            if (0.0f == t && (float)dt > 0.0001f) goto done;
            if (fwd != 0 && 0.0f == lp->f18 && p->f00 < p->f18 - 0.0001f) goto done;
            if (fwd == 0 && 0.0f == lp->f18 && p->f00 > 0.0001f) goto done;
            if (fwd != 0) {
                if (p->u4 >= tr->count8 - 2) {
                    if (tr->flagsA & 0x200) {
                        if ((unsigned short)fn_8018A448(tr, fn_80196688(tr, tr->count8 - 1)) == 0) {
                            p->f00 = p->f18;
                            p->u6 = p->u6 & ~1;
                            goto done;
                        }
                        if (lp->u20 != 0 && lbl_8054DBC4 == 0.0f && lp->u20 - 1 != tr - lt->tracks) {
                            p->f00 = p->f18;
                            goto done;
                        }
                        p->u4 = 0;
                        p->u6 = p->u6 & ~4;
                    } else {
                        p->f00 = p->f18;
                        p->u6 = p->u6 & ~1;
                        goto done;
                    }
                } else {
                    p->u4++;
                    char* nx = fn_80196688(tr, p->u4);
                    if (dt == 0 && (*(unsigned short*)(nx + 2) & 2)) {
                        p->u6 |= 4;
                    } else {
                        p->u6 = p->u6 & ~4;
                    }
                }
                float a = p->f00;
                float b = p->f18;
                p->f00 = 0.0f;
                if (fn_80016250(b - a) < 0.0001f) continue;
            } else {
                if (p->u4 == 0) {
                    if (tr->flagsA & 0x200) {
                        if ((unsigned short)fn_8018A448(tr, fn_80196688(tr, tr->count8 - 1)) == 0) {
                            p->f00 = p->f18;
                            p->u6 = p->u6 & ~1;
                            goto done;
                        }
                        p->u4 = tr->count8 - 2;
                        p->u6 = p->u6 & ~4;
                    } else {
                        p->f00 = 0.0f;
                        p->u6 = p->u6 & ~1;
                        goto done;
                    }
                } else {
                    p->u4--;
                    p->u6 = p->u6 & ~4;
                }
                p->f00 = (float)fn_801880C8(tr, p->u4) / (float)lt->kindC;
            }
            if (0.0f == lp->f18 && (float)dt > 0.0001f) goto done;
        }
    }
done:
    return lp->f18;
}

// ---- 801880C8 ----
// Difference between the values of entry idx and idx + 1 (0 for the last entry).
extern "C" unsigned short fn_801880C8(EVE_tt_Track* tr, unsigned short idx) {
    if (tr->items == 0) return 0;
    if ((long)idx == (long)tr->count8 - 1) return 0;
    unsigned long a = fn_80188144(tr, idx);
    unsigned long b = fn_80188144(tr, idx + 1);
    return (unsigned short)(b - a);
}

// ---- 80188144 ----
// Defined after its caller fn_801880C8 (not inlined into it; see guide pitfalls).
// Item value of track entry idx (0xFFFF when the item is missing).
extern "C" unsigned long fn_80188144(EVE_tt_Track* tr, unsigned short idx) {
    if (tr->items == 0) return 0;
    char* it = fn_80196688(tr, idx);
    if (it != 0) return fn_8018A448(tr, it);
    return 0xFFFF;
}

// ---- 801881A8 ----
// Plays the transform-like tracks (kinds 2, 3, 4, 5, 15, 16) of one track from the list time t: walks the keys
// while the cursor passes their end, plays the event of each key reached and keeps the first key reached at list
// time 0 (restored at the end). Loops back to key 0 for looping tracks (flagsA 0x200). Returns the remaining list
// time lp->f18.
extern "C" float fn_801881A8(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, float t,
                             unsigned char kind, MTH_tt_TrMatrix* in) {
    char* ev;
    unsigned short savedIdx;
    unsigned long fl;
    long played;
    long wrapped;
    char* ev1;
    unsigned long v0;
    unsigned long v1;
    unsigned short f;
    float savedF;
    lp->f18 = t;
    savedIdx = 0xFFFF;
    savedF = 0.0f;
    wrapped = 0;
    for (;;) {
        lp->f14 = t - lp->f18;
        if (p->u4 >= tr->count8 - 1) goto end;
        ev = fn_80196688(tr, p->u4);
        v0 = fn_8018A448(tr, ev);
        fl = fn_80088C34(tr, ev);
        ev1 = fn_80196688(tr, p->u4 + 1);
        v1 = fn_8018A448(tr, ev1);
        fn_80088C34(tr, ev1);
        p->f18 = (float)(unsigned short)(v1 - v0) / (float)lt->kindC;
        if (0.0f == lp->f18 && savedIdx == 0xFFFF) {
            savedIdx = p->u4;
            savedF = p->f00;
        }
        if (p->f00 + lp->f18 > p->f18 - 0.0001f) {
            if (p->u4 != tr->count8 - 2 && tr->kindC != 0x0F && wrapped == 0) {
                if (fn_80187614(lt, tr, ev, lp, p) != 0) {
                    wrapped = 1;
                    continue;
                }
                wrapped = 1;
                p->u4 = tr->count8 - 2;
                p->u6 = p->u6 & ~4;
                p->f00 = 0.0f;
                ev = fn_80196688(tr, p->u4);
                fn_8018A448(tr, ev);
                fl = fn_80088C34(tr, ev);
                p->f18 = 0.0f;
                if (0.0f == lp->f18 && savedIdx == 0xFFFF) {
                    savedIdx = p->u4;
                    savedF = p->f00;
                }
            } else {
                lp->f18 = lp->f18 - (p->f18 - p->f00);
                if (lp->f18 < 0.0001f) lp->f18 = 0.0f;
            }
            p->f00 = p->f18;
        } else {
            p->f00 = p->f00 + lp->f18;
            lp->f18 = 0.0f;
        }
        lp->f14 = t - lp->f18;
        f = fl;
        played = 0;
        if (!(f & 6) && !((f & 8) && (p->u6 & 4))) {
            switch (tr->kindC) {
            case 2:
                if (p->u4 == tr->count8 - 2) {
                    fn_80192A80(tr, ev, lp, p, in);
                    played = 1;
                } else if (0.0f == lp->f18) {
                    fn_80192A80(tr, ev, lp, p, in);
                }
                break;
            case 3:
                if (p->u4 == tr->count8 - 2) {
                    EVE::RotationEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p, in);
                    played = 1;
                } else if (0.0f == lp->f18) {
                    EVE::RotationEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p, in);
                }
                break;
            case 4:
                if (p->u4 == tr->count8 - 2) {
                    EVE::ScaleEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p, in);
                    played = 1;
                } else if (0.0f == lp->f18) {
                    EVE::ScaleEvent_Play(tr, (EVE_tt_BaseEvent*)ev, lp, p, in);
                }
                break;
            case 5:
                EVE::MorphingEvent_Play(lt, tr, (EVE_tt_BaseEvent*)ev, lp, p);
                break;
            case 15:
                fn_8018A90C(tr, ev, lp, p);
                break;
            case 16:
                EVE::AnimSnapEvent_Play(lt, tr, p->u4, lp, p, t);
                break;
            }
            p->u6 |= 4;
        }
        if (played != 0) {
            p->u4 = tr->count8 - 1;
            p->f00 = 0.0f;
            goto restore;
        }
        if (0.0f == lp->f18 && p->f00 < p->f18 - 0.0001f) goto restore;
        if (p->u4 != tr->count8 - 1) {
            p->u4++;
            p->f00 = 0.0f;
            p->u6 = p->u6 & ~4;
            continue;
        }
    end:
        if (tr->flagsA & 0x200) {
            p->u4 = 0;
            p->f00 = 0.0f;
            p->u6 = p->u6 & ~4;
            if (0.0f == lp->f18) goto restore;
            continue;
        }
        p->f00 = 0.0f;
        break;
    }
restore:
    if (savedIdx != 0xFFFF && p->u4 != savedIdx) {
        p->u4 = savedIdx;
        p->f00 = savedF;
        p->u6 = p->u6 & ~4;
    }
    return lp->f18;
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
            if (p->p14 == 0) continue;
            void* o = *(void**)p->p14;
            if (o != 0) {
                if (fn_801C828C(lbl_8054E004, o) != 0) {
                    *(unsigned long*)((char*)o + 8) |= 0x10000000;
                    ((EVE_Snd*)o)->f4();
                }
            }
            *(void**)p->p14 = 0;
        } else {
            lp->u20 = i + 1;
            fn_80187828(lt, lp, tr, p, t, 0);
            return;
        }
    }
}

// ---- 8018899C ----
void EVE::PlayTreEvts(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t) {
    EVE_tt_Track* tr;
    EVE_tt_Param* p;
    unsigned long i;
    SyncWithSoundTrack(lt, lp, t);
    if (lt->flags8 & 0x100) {
        AllTracksBeforePlay(lt, lp);
    }
    for (i = 0; i < lt->count; i++) {
        tr = lt->tracks + i;
        p = lp->params + i;
        if (tr->count8 < 2) continue;
        if (tr->flagsA & 0x1000) continue;
        if (!(p->u6 & 1)) continue;
        if (p->obj8 == 0) continue;
        if (lp->u20 != 0 && i == lp->u20 - 1) continue;
        if (lp->u20 != 0 && !lbl_8054DBC4) {
            float f30 = fn_80196C68(lt, lp, lp->u20 - 1);
            float f29 = fn_80196C68(lt, lp, i);
            if (f30 - f29 < 0.0f) {
                if (f29 >= fn_80196B88(lt, i)) {
                    f29 = 0.0f;
                    fn_80196F4C(lt, lp, i, 1, 0, f29);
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
void EVE::PlayTrlIK(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp) {
    EVE_tt_Track* tr;
    EVE_tt_Param* p;
    unsigned long i;
    if (lp->u10 == 0) return;
    lp->u10 = 0;
    for (i = 0; i < lt->count; i++) {
        tr = lt->tracks + i;
        p = lp->params + i;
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

struct EVE_tt_Sub { char pad[0xC]; const MTH_tt_TrMatrix* m; };

// ---- 80188C50 ----
// f32_PlayTrlAni: plays the animation tracks of a list; returns the value of the last track evaluated.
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
    if (skl != 0 && *(unsigned long*)((char*)lt + 0x24) != 0 && *(unsigned long*)(*(char**)((char*)skl + 0x20) + 0x1C) != 0) {
        r = fn_80188E6C(lt, lp, flags | 2, skl, in, t);
        if ((flags & 2) == 0) {
            float t30 = fn_80196C68(lt, lp, 0);
            void* a = fn_801A5CD4();
            fn_801A5DCC(a, skl, *(unsigned long*)((char*)lt + 0x24), t30);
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
        EVE_tt_Sub* q = *(EVE_tt_Sub**)((char*)sub + 8);
        MTH_TrMatrixMul(out, q != 0 ? q->m : 0, &m8);
    }
    lp->flags4 &= ~4UL;
    return r;
}

// ---- 80188E6C ----
// f32_PlayTrlAni body: plays the transform tracks (kinds 2-5) of a list, either in track order or in the order of
// the skeleton's channel lists (skl+0x7C, enabled when lbl_8054DE40 is set), resetting the objects whose track is
// disabled; then rebuilds the local matrices of the skeleton's objects relative to its root. Returns the list time
// of the last track played.
// NONMATCHING: 96.7% logic verified block by block; the target re-tests kind & 0x80 inside the loop where our
// build hoists it into r31 (one more saved GPR, frame 0x1B0 instead of 0x1A0, registers shifted by one); tried: local
// copies, unsigned long / == 0x80 forms, nested ifs, declaration moves (none stops the loop-invariant hoist)
struct EVE_tt_Skl {
    char pad00[0x18];
    unsigned long root18;              // +0x18
    char pad1c[8];
    char* objs24;                      // +0x24 object table
    unsigned long stride28;            // +0x28
    char pad2c[4];
    unsigned long nobjs30;             // +0x30
    char pad34[0x3C];
    unsigned long nlists70;            // +0x70 last channel list index
    char pad74[8];
    unsigned long* lists7c[1];         // +0x7C channel lists: {active, flags, unsigned short idx[]}
};
extern long lbl_8054DE40;
extern "C" long fn_800FA8AC(void* skl, unsigned long idx, long bit, long set);
extern "C" unsigned long fn_800858BC(void* o);
extern "C" unsigned long fn_800858D8(void* o);
extern "C" float fn_801881A8(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, float t,
                             unsigned char kind, MTH_tt_TrMatrix* in);

extern "C" float fn_80188E6C(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned char kind, void* skl,
                             MTH_tt_TrMatrix* in, float t) {
    MTH_tt_TrMatrix m98;
    MTH_tt_TrMatrix m8;
    EVE_tt_Skl* s = (EVE_tt_Skl*)skl;
    float cur = -1.0f;
    void* sub = 0;
    unsigned long i = 0;
    unsigned long j;
    unsigned short* list;
    if (skl != 0 && lbl_8054DE40 != 0 && !(kind & 2) && !(lt->flags8 & 0x10) && s->lists7c[0] != 0) {
        list = (unsigned short*)(s->lists7c[0] + 2);
        j = 0;
    } else {
        j = 0;
        list = 0;
    }
    long reset = 0;
    if (!(kind & 2) && (lp->flags4 & 1)) {
        reset = 1;
    }
    float r = t;
    if (lt->flags8 & 0x100) {
        EVE::AllTracksBeforePlay(lt, lp);
    }
    for (;;) {
        while (i < lt->count) {
            EVE_tt_Track* tr = lt->tracks + i;
            EVE_tt_Param* p = lp->params + i;
            unsigned short k = tr->kindC;
            if (!((k >= 2 && k <= 4) || k == 5)) {
                if (list != 0) {
                    i = *++list;
                } else {
                    i++;
                }
                continue;
            }
            if ((kind & 2) && tr->subE != 0) {
                lp->flags4 |= 1;
                return r;
            }
            if (skl != 0) {
                fn_800FA8AC(skl, p->u10, (k == 2) ? 1 : (k == 3) ? 2 : 4, 1);
            }
            if ((((unsigned char)kind & 0x80) && tr->kindC == 2 && tr->subE > 1) || ((tr->u18 & 0x10000) && i != 0)) {
                if (p->obj8 != 0) {
                    unsigned long f = fn_800858BC(p->obj8);
                    unsigned long g = fn_800858D8(p->obj8);
                    if (g != f) {
                        p->obj8->HieSetFather((OBJ*)fn_800858D8(p->obj8));
                    }
                }
                fn_801875CC(tr, p);
                if (list != 0) {
                    i = *++list;
                } else {
                    i++;
                }
                continue;
            }
            if (reset != 0 && tr->subE != 0) {
                fn_80196F4C(lt, lp, i, 1, 0, cur);
            }
            tr->flagsA = tr->flagsA & ~0x200;
            if (tr->count8 == 0 || (tr->flagsA & 0x1000) || p->obj8 == 0) {
                if (p->obj8 != 0) {
                    unsigned long f = fn_800858BC(p->obj8);
                    unsigned long g = fn_800858D8(p->obj8);
                    if (g != f) {
                        p->obj8->HieSetFather((OBJ*)fn_800858D8(p->obj8));
                    }
                }
                fn_801875CC(tr, p);
                if (list != 0) {
                    i = *++list;
                } else {
                    i++;
                }
                continue;
            }
            if (p->obj8 != 0) {
                *(unsigned long*)((char*)p->obj8 + 0x18) &= ~8;
            }
            if (cur == -1.0f && tr->subE == 0) {
                cur = fn_80196C68(lt, lp, i);
            }
            r = fn_801881A8(lt, lp, tr, p, t, kind, in);
            if (list != 0) {
                i = *++list;
            } else {
                i++;
            }
        }
        if (list == 0) break;
        while (++j <= s->nlists70) {
            unsigned long* e = s->lists7c[j];
            if (e[0] != 0) {
                list = (unsigned short*)(e + 2);
                i = *list;
                if (e[1] & 0x80000000) {
                    e[1] &= 0x7FFFFFFF;
                    reset = 1;
                }
                goto next;
            }
        }
        break;
    next:;
    }
    if (reset != 0) {
        lp->flags4 &= ~1;
    }
    unsigned long kb = kind & 0x10;
    if (skl != 0 && !(lt->flags8 & 0x10) && kb == 0) {
        sub = fn_800852EC(skl, 0);
    }
    if (sub != 0) {
        EVE_tt_Sub* q = *(EVE_tt_Sub**)((char*)sub + 8);
        MTH_TrMatrixInvert(&m98, q != 0 ? q->m : 0);
        for (unsigned long n = 0; n < s->nobjs30; n++) {
            if (fn_800FA8AC(skl, n, 7, 0) != 0) {
                OBJ* o = *(OBJ**)(s->objs24 + n * s->stride28);
                if ((void*)o != sub) {
                    unsigned long ro = fn_800858BC(o);
                    if (ro == s->root18) {
                        EVE_tt_Sub* q2 = *(EVE_tt_Sub**)((char*)o + 8);
                        MTH_TrMatrixMul(&m8, q2 != 0 ? q2->m : 0, &m98);
                        o->SetLocalMatrix(&m8);
                    }
                }
            }
        }
    }
    return r;
}

// ---- 801893B4 ----
extern "C" void fn_801893B4(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned char kind, float t) {
    for (unsigned long i = 0; i < lt->count; i++) {
        EVE_tt_Track* tr = lt->tracks + i;
        unsigned short k = tr->kindC;
        if (k >= 2 && k <= 4) continue;
        if (k == 5) continue;
        if (tr->count8 == 0) continue;
        if (tr->flagsA & 0x1000) continue;
        EVE_tt_Param* p = lp->params + i;
        if (!(p->u6 & 1)) continue;
        if (p->obj8 == 0) continue;
        fn_80187828(lt, lp, tr, p, t, kind);
    }
}

#define EVE_F(p, off) (*(float*)((char*)(p) + (off)))
struct EVE_tt_TrM { MTH_tt_Matrix44 m0; MTH_tt_Matrix44 m40; MTH_tt_Vector3 t; unsigned long flags; };
inline MTH_tt_Matrix44* EVE_ObjRot(void* o) { return &((EVE_tt_TrM*)fn_8006D108(o, 1, 1))->m40; }
// ---- 80189494 ----
// Object transform update: copies the object matrix, adds the rotated source translation (doT), sets the rotation
// part from the source 3x3 (doR) and, when the source 3x3 is the identity, swaps in the second 3x3 (doM).
// The paired-single blocks are inline asm over `register float` locals (hand-written in the original); plain C for the
// translation: dst.t += src.t * (3x3 part of the object matrix) (row-vector form); the product is also kept in o.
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
        register float g0, g1, g2, g3, g4, g5, g6, g7;
        asm {
            psq_l g0, 0x80(s), 0, 0
            psq_l g2, 0x40(m), 0, 0
            psq_l g1, 0x88(s), 1, 0
            ps_muls0 g3, g2, g0
            psq_l g2, 0x50(m), 0, 0
            psq_l g5, 0x58(m), 1, 0
            psq_l g6, 0x80(d), 0, 0
            ps_madds1 g4, g2, g0, g3
            psq_l g2, 0x60(m), 0, 0
            psq_l g7, 0x88(d), 1, 0
            ps_madds0 g3, g2, g1, g4
            psq_l g4, 0x48(m), 1, 0
            ps_merge00 g2, g4, g5
            psq_l g5, 0x68(m), 1, 0
            ps_add g6, g6, g3
            psq_st g3, 0x0(ot), 0, 0
            ps_mul g4, g0, g2
            psq_st g6, 0x80(d), 0, 0
            ps_mul g2, g1, g5
            ps_sum0 g0, g4, g5, g4
            ps_add g0, g2, g0
            psq_st g0, 0x8(ot), 1, 0
            ps_add g0, g7, g0
            psq_st g0, 0x88(d), 1, 0
        }
    }
    if (doR != 0) {
        MTH_Matrix33MulTr(&sp, (const MTH_tt_Matrix44*)((char*)src + 0x40), (const MTH_tt_Vector3*)((char*)src + 0x70),
                          EVE_ObjRot(obj));
        MTH_TrMatrixSetRotation(dst, &sp);
    }
    if (doM != 0) {
        fn_8003A818((float*)&sp, src);
        MTH_tt_Matrix44* spp = &sp;
        if (fn_80016250(sp.m[0][0] - lbl_8054F078) < lbl_8054F238 &&
            fn_80016250(sp.m[1][1] - lbl_8054F078) < lbl_8054F238 &&
            fn_80016250(sp.m[2][2] - lbl_8054F078) < lbl_8054F238 &&
            fn_80016250(sp.m[0][1]) < lbl_8054F238 && fn_80016250(sp.m[0][2]) < lbl_8054F238 &&
            fn_80016250(sp.m[1][0]) < lbl_8054F238 && fn_80016250(sp.m[1][2]) < lbl_8054F238 &&
            fn_80016250(sp.m[2][0]) < lbl_8054F238 && fn_80016250(sp.m[2][1]) < lbl_8054F238) {
            unsigned long f = *(unsigned long*)((char*)dst + 0x8C);
            register char* d = (char*)dst;
            register float c0, c1, c2, c3, c4, c5, c6, c7;
            asm {
                psq_l c0, 0x40(d), 0, 0
                psq_l c1, 0x48(d), 0, 0
                psq_l c2, 0x50(d), 0, 0
                psq_l c3, 0x58(d), 0, 0
                psq_l c4, 0x60(d), 0, 0
                psq_l c5, 0x68(d), 0, 0
                psq_l c6, 0x70(d), 0, 0
                psq_l c7, 0x78(d), 0, 0
                psq_st c0, 0x0(d), 0, 0
                psq_st c1, 0x8(d), 0, 0
                psq_st c2, 0x10(d), 0, 0
                psq_st c3, 0x18(d), 0, 0
                psq_st c4, 0x20(d), 0, 0
                psq_st c5, 0x28(d), 0, 0
                psq_st c6, 0x30(d), 0, 0
                psq_st c7, 0x38(d), 0, 0
            }
            *(unsigned long*)((char*)dst + 0x8C) = f & ~1UL;
        } else {
            MTH_Matrix44Mul33((MTH_tt_Matrix44*)dst, spp, (const MTH_tt_Matrix44*)((char*)dst + 0x40));
            *(unsigned long*)((char*)dst + 0x8C) |= 1UL;
        }
    }
}

// ---- 80189704 ----
// Builds the current local matrix of a list from its first translation track (kind 2) and first rotation track
// (kind 3): interpolates between key idx and idx + 1 with the cursor ratio p->f00 / segment length.
struct MTH_tt_Quaternion { float x, y, z, w; };
extern "C" void fn_80192E28(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Vector3* out);
extern "C" MTH_tt_Vector3* fn_80192D84(EVE_tt_Track* tr, unsigned short idx);
extern "C" void fn_8018F65C(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Quaternion* out);
extern "C" MTH_tt_Quaternion* fn_8018F578(EVE_tt_Track* tr, unsigned short idx);
void MTH_QuaternionBlend(MTH_tt_Matrix44* d, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t);
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44* d, const MTH_tt_Quaternion* q);

extern "C" void fn_80189704(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, MTH_tt_TrMatrix* out) {
    MTH_tt_Vector3 v34;
    MTH_tt_Vector3 v28;
    MTH_tt_Quaternion q18;
    MTH_tt_Quaternion q8;
    EVE_tt_Track* tr;
    EVE_tt_Param* p;
    char* e0;
    char* e1;
    unsigned short idx;
    if (lp == 0 || lt == 0 || out == 0) return;
    memset(out, 0, 0x90);
    EVE_F(out, 0x00) = EVE_F(out, 0x14) = EVE_F(out, 0x28) = EVE_F(out, 0x3C) = EVE_F(out, 0x40) =
        EVE_F(out, 0x54) = EVE_F(out, 0x68) = EVE_F(out, 0x7C) = 1.0f;
    unsigned long i;
    for (i = 0; i < lt->count; i++) {
        if (lt->tracks[i].kindC == 2 && lt->tracks[i].subE == 0) break;
    }
    if (i < lt->count) {
        tr = lt->tracks + i;
        p = lp->params + i;
        idx = p->u4;
        if (idx >= tr->count8 - 1) idx = tr->count8 - 2;
        e0 = fn_80196688(tr, idx);
        if (e0 == 0) return;
        e1 = fn_80196688(tr, idx + 1);
        unsigned long v0 = fn_8018A448(tr, e0);
        float r;
        if (e1 != 0) {
            unsigned long v1 = fn_8018A448(tr, e1);
            if ((unsigned short)v0 < (unsigned short)v1) {
                r = p->f00 / ((float)(unsigned short)(v1 - v0) / (float)lt->kindC);
            } else {
                r = 0.0f;
            }
        } else {
            r = 0.0f;
        }
        MTH_tt_Vector3* a;
        MTH_tt_Vector3* b;
        if (tr->u18 & 0x04000000) {
            fn_80192E28(tr, idx, &v34);
            a = &v34;
            if (e1 != 0) {
                fn_80192E28(tr, idx + 1, &v28);
                b = &v28;
            } else {
                b = 0;
            }
        } else if (tr->u18 & 0x20000) {
            a = fn_80192D84(tr, idx);
            b = fn_80192D84(tr, idx + 1);
        } else {
            a = (MTH_tt_Vector3*)(e0 + 8);
            b = (e1 != 0) ? (MTH_tt_Vector3*)(e1 + 8) : 0;
        }
        if (a != 0) {
            register MTH_tt_Vector3* s = a;
            register char* d = (char*)out;
            register float k = 1.0f - r;
            register float xy, z;
            asm {
                psq_l xy, 0(s), 0, 0
                ps_muls0 xy, xy, k
                psq_st xy, 0x80(d), 0, 0
                psq_l z, 8(s), 1, 0
                ps_muls0 k, z, k
                psq_st k, 0x88(d), 1, 0
            }
        }
        if (b != 0) {
            register MTH_tt_Vector3* s = b;
            register char* d = (char*)out;
            register float k = r;
            register float sz, dz, sxy, dxy;
            asm {
                psq_l dxy, 0x80(d), 0, 0
                psq_l sxy, 0(s), 0, 0
                lfs dz, 0x88(d)
                lfs sz, 8(s)
                ps_madds0 dxy, sxy, k, dxy
                fmadds dz, sz, k, dz
                psq_st dxy, 0x80(d), 0, 0
                stfs dz, 0x88(d)
            }
        }
    }
    for (i = 0; i < lt->count; i++) {
        if (lt->tracks[i].kindC == 3 && lt->tracks[i].subE == 0) break;
    }
    if (i < lt->count) {
        tr = lt->tracks + i;
        p = lp->params + i;
        idx = p->u4;
        if (idx == tr->count8 - 1) idx = tr->count8 - 2;
        e0 = fn_80196688(tr, idx);
        if (e0 == 0) return;
        e1 = fn_80196688(tr, idx + 1);
        unsigned long v0 = fn_8018A448(tr, e0);
        float r;
        if (e1 != 0) {
            unsigned long v1 = fn_8018A448(tr, e1);
            if ((unsigned short)v0 < (unsigned short)v1) {
                r = p->f00 / ((float)(unsigned short)(v1 - v0) / (float)lt->kindC);
            } else {
                r = 0.0f;
            }
        } else {
            r = 0.0f;
        }
        MTH_tt_Quaternion* a;
        MTH_tt_Quaternion* b;
        if (tr->u18 & 0x0F000000) {
            fn_8018F65C(tr, idx, &q18);
            a = &q18;
            if (e1 != 0) {
                fn_8018F65C(tr, idx + 1, &q8);
                b = &q8;
            } else {
                b = 0;
            }
        } else if (tr->u18 & 0x20000) {
            a = fn_8018F578(tr, idx);
            if (e1 != 0) {
                b = fn_8018F578(tr, idx + 1);
            } else {
                b = 0;
            }
        } else {
            a = (MTH_tt_Quaternion*)(e0 + 8);
            b = (e1 != 0) ? (MTH_tt_Quaternion*)(e1 + 8) : 0;
        }
        if (a == 0) return;
        if (e1 != 0 && b != 0) {
            MTH_QuaternionBlend(&((EVE_tt_TrM*)out)->m40, a, b, r);
        } else {
            MTH_QuaternionToMatrix44(&((EVE_tt_TrM*)out)->m40, a);
        }
        MTH_TrMatrixSetRotation(out, &((EVE_tt_TrM*)out)->m40);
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
EVE_tt_CtrlPts* EVE::pt_LoadControlPoints(unsigned long** cur) {
    EVE_tt_CtrlPts* c;
    unsigned long i;
    unsigned long nk;
    c = (EVE_tt_CtrlPts*)fn_8001CBD8(lbl_804A807C, 0xC);
    memset(c, 0, 0xC);
    c->numPts = fn_8002CCDC(cur, 2, 0, 0);
    nk = u32_GetNumTimeKeys(c);
    c->p4 = (float*)fn_8001CBD8(lbl_804A807C, c->numPts * 0xC);
    for (i = 0; i < c->numPts; i++) {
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
        } else {
            float t0;
            float len;
            if (i == 0) {
                t0 = 0.0f;
                len = c->p8[i];
            } else {
                t0 = c->p8[i - 1];
                if (i == n - 1) {
                    len = 1.0f - t0;
                } else {
                    len = c->p8[i] - t0;
                }
            }
            *localT = (t - t0) / len;
        }
    }
    return i;
}
