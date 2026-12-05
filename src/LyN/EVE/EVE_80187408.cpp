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
    char pad0d[7];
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
    char pad00[4];
    unsigned long flags4;              // +0x04
    OBJ* obj8;                         // +0x08
    EVE_tt_Param* params;              // +0x0C
    unsigned long u10;                 // +0x10
    char pad14[0xc];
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
};

extern "C" void fn_801972F8(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_Param* p);
extern "C" void fn_801972C4(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long i);
extern "C" void fn_80196F4C(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long i, float t,
                            unsigned long d, long flag);
extern "C" char* fn_80196688(EVE_tt_Track* tr, unsigned short idx);
extern "C" unsigned long fn_8018A448(const void* tr, const void* item);
extern "C" void fn_80187828(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, float t,
                            long flag);
extern "C" void* fn_800852EC(void* a, unsigned long idx);
extern "C" void* fn_8006D108(void* obj, long a, long b);
extern "C" void fn_8003A818(float* out, const void* src);
extern "C" float fn_80016250(float x);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* v, const MTH_tt_Matrix44* b);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* m);
void MTH_Matrix44Mul33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void* memcpy(void* d, const void* s, unsigned long n);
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
// NONMATCHING: 87% item fetch branch layout and float scheduling differ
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
// NONMATCHING: 55% paired-single matrix blocks written as plain C (scheduling and frame layout differ)
extern "C" void fn_80189494(MTH_tt_TrMatrix* dst, void* obj, const MTH_tt_TrMatrix* src, long doT, long doR,
                            long doM) {
    void* m0 = fn_8006D108(obj, 1, 1);
    if ((void*)dst != m0) {
        memcpy(dst, m0, 0x90);
    }
    if (doT != 0) {
        char* m = (char*)fn_8006D108(obj, 1, 1);
        char* s = (char*)src;
        float tx = EVE_F(s, 0x80);
        float ty = EVE_F(s, 0x84);
        float tz = EVE_F(s, 0x88);
        float ox = EVE_F(m, 0x40) * tx + EVE_F(m, 0x50) * ty + EVE_F(m, 0x60) * tz;
        float oy = EVE_F(m, 0x44) * tx + EVE_F(m, 0x54) * ty + EVE_F(m, 0x64) * tz;
        float oz = EVE_F(m, 0x48) * tx + EVE_F(m, 0x58) * ty + EVE_F(m, 0x68) * tz;
        EVE_F(dst, 0x80) = EVE_F(dst, 0x80) + ox;
        EVE_F(dst, 0x84) = EVE_F(dst, 0x84) + oy;
        EVE_F(dst, 0x88) = EVE_F(dst, 0x88) + oz;
    }
    if (doR != 0) {
        void* m = fn_8006D108(obj, 1, 1);
        MTH_tt_Matrix44 sp;
        MTH_Matrix33MulTr(&sp, (const MTH_tt_Matrix44*)((char*)src + 0x40), (const MTH_tt_Vector3*)((char*)src + 0x70),
                          (const MTH_tt_Matrix44*)((char*)m + 0x40));
        MTH_TrMatrixSetRotation(dst, &sp);
    }
    if (doM != 0) {
        MTH_tt_Matrix44 sp;
        fn_8003A818((float*)&sp, src);
        bool ident = true;
        float diag[3] = {sp.m[0][0], sp.m[1][1], sp.m[2][2]};
        for (int k = 0; k < 3; k++) {
            if (!(fn_80016250(diag[k] - lbl_8054F078) < lbl_8054F238)) ident = false;
        }
        if (ident) {
            if (!(fn_80016250(sp.m[0][1]) < lbl_8054F238) || !(fn_80016250(sp.m[0][2]) < lbl_8054F238) ||
                !(fn_80016250(sp.m[1][0]) < lbl_8054F238) || !(fn_80016250(sp.m[1][2]) < lbl_8054F238) ||
                !(fn_80016250(sp.m[2][0]) < lbl_8054F238) || !(fn_80016250(sp.m[2][1]) < lbl_8054F238)) {
                ident = false;
            }
        }
        if (ident) {
            char* d = (char*)dst;
            memcpy(d, d + 0x40, 0x40);
            *(unsigned long*)(d + 0x8C) &= ~1UL;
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
