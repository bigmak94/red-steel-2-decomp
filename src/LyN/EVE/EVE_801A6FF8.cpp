// EVE / SDP / MorphContext functions, 0x801A6FF8-0x801A7C78 (packet D0409): SDP prefetch and apply,
// the EVE dialog track and event loaders and the dialog play, and the MorphContext target blending.
#include "LyN/lyn.h"

struct LOA_tt_Ref;
struct MTH_tt_Curve;
struct K3D_material;
struct ACT_MorphExpression;
struct EVE_tt_ListTracks;
struct EVE_tt_Track;
struct EVE_tt_ListParams;
struct EVE_tt_Param;

extern void* lbl_8054E004;      // sound manager (SLib); its +0xA68 is the prefetch object
extern void* lbl_8054DDF0;      // engine state pointer (dialog scratch block)

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, long c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" MTH_tt_Vector3* pt_GetTranslation__3OBJFUl(void* obj, unsigned long a);
extern "C" MTH_tt_Vector3* pt_GetMicroOrientation__4SLibFl(void* self, long idx);
extern "C" void PostRequest__13SLib_prefetchFPC9SLib_fileUlUlUl(void* self, const void* file, unsigned long a,
                                                               unsigned long b, unsigned long c);
extern "C" void fn_801C8C1C(void* self, void* file);
extern "C" void fn_80193C7C(EVE_tt_Track* tr);
extern "C" char* fn_80196688(EVE_tt_Track* tr, unsigned short idx);
extern "C" char* fn_8018A2FC(EVE_tt_Track* tr, unsigned long idx, unsigned long* a, unsigned short* b);
extern "C" unsigned long fn_8002CCDC(void** cur, long kind, long a, long b);
extern "C" void fn_800312A4(unsigned long id, void** out, void* (*cb)(LOA_tt_Ref*), void* obj, long z);
extern "C" void* p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref(LOA_tt_Ref* ref);
extern "C" unsigned long* LoadTrigger__3SCRFP15SCR_tt_Trigger_Pv(void* trig, unsigned long* cur);
extern "C" void ResolveTrigger__3SCRFP15SCR_tt_Trigger_UlPc(void* trig, unsigned long a, char* b);
extern "C" void CallTrigger__3SCRFP15SCR_tt_Trigger_Ul(void* trig, unsigned long on);
extern "C" unsigned long LOA_pt_KeySearchRealAddress__FUlUl(unsigned long key, unsigned long a);
extern "C" unsigned long* pt_IDToTextID__3TXTFUlP16TXT_tt_TextLang_(unsigned long id, void* lang);
K3D_material* STR2_GetMaterial();
void STR2_SetMaterial(K3D_material* m);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);

// ---- SDP (script data point), 0x3C bytes, see EVE_801A657C.cpp ----
struct SDP {
    virtual void f0(long flags);
    char pad04[0x0a - 0x04];
    short unk0a;
    char pad0c[0x18 - 0x0c];
    OBJ* unk18;                         // 0x18
    char pad1c[4];
    void* ref20;                        // 0x20: list of SLib file pointers
    unsigned long unk24;
    unsigned long activator;            // 0x28
    float r2c;                          // 0x2c
    float r30;                          // 0x30
    unsigned long mode34;               // 0x34
    long flag38;                        // 0x38
    MTH_tt_Vector3* pt_GetActorPos(unsigned long a) const;
    void RequestPrefetch();
    void DestroyPrefetch();
    void Apply();
};

struct SDP_List_ { unsigned long count; void** items; };

// ---- 801A6FF8 ----
MTH_tt_Vector3* SDP::pt_GetActorPos(unsigned long a) const {
    if (a == 0) return 0;
    if (a <= 0xc7) return pt_GetMicroOrientation__4SLibFl(lbl_8054E004, (long)(a - 100));
    return (a != 0) ? pt_GetTranslation__3OBJFUl((void*)a, 1) : 0;
}

// ---- 801A7034 ----
void SDP::RequestPrefetch() {
    void* pf = *(void**)((char*)lbl_8054E004 + 0xa68);
    for (unsigned long i = 0; i < ((SDP_List_*)ref20)->count; i++) {
        void* f = ((SDP_List_*)ref20)->items[i];
        if (f != 0) PostRequest__13SLib_prefetchFPC9SLib_fileUlUlUl(pf, f, 0x80, 0, 0);
    }
    flag38 = 1;
}

// ---- 801A70B4 ----
void SDP::DestroyPrefetch() {
    void* pf = *(void**)((char*)lbl_8054E004 + 0xa68);
    for (unsigned long i = 0; i < ((SDP_List_*)ref20)->count; i++) {
        void* f = ((SDP_List_*)ref20)->items[i];
        if (f != 0) fn_801C8C1C(pf, f);
    }
    flag38 = 0;
}

// ---- 801A7128 ----
// NONMATCHING: 99.5% threshold compare loaded into f2 instead of f0 (register allocation only)
void SDP::Apply() {
    if (ref20 == 0) return;
    if (activator == 0) return;
    MTH_tt_Vector3* p = pt_GetActorPos(activator);
    if (p == 0) return;
    MTH_tt_Vector3* o = pt_GetTranslation__3OBJFUl(unk18, 1);
    MTH_tt_Vector3 d;
    register MTH_tt_Vector3* _p = p;
    register MTH_tt_Vector3* _o = o;
    register MTH_tt_Vector3* _d = &d;
    asm {
        psq_l f0, 0(_p), 0, 0
        psq_l f1, 0(_o), 0, 0
        ps_sub f0, f0, f1
        psq_st f0, 0(_d), 0, 0
        psq_l f1, 8(_o), 1, 0
        psq_l f0, 8(_p), 1, 0
        ps_sub f0, f0, f1
        psq_st f0, 8(_d), 1, 0
    }
    float mag = PSVECMag(&d);
    if (mode34 == 1) {
        if (flag38 == 0 && mag < r2c) RequestPrefetch();
    } else if (mode34 == 2) {
        if (flag38 != 0 && mag < r30) DestroyPrefetch();
    } else if (mode34 == 3) {
        if (flag38 != 0) {
            if (mag > r30) DestroyPrefetch();
        } else {
            if (mag < r2c) RequestPrefetch();
        }
    }
}

// ---- 801A7254 ----
extern "C" void fn_801A7254() {}

// ---- EVE dialog objects (Track+4 of an EVE_tt_Track) ----
struct EVE_Dialog_ {
    unsigned long f00;                  // bit 0: trigger already resolved
    char trig04[0x50];                  // SCR trigger block
    unsigned long f54;                  // active flag (0 = nothing to play)
    unsigned long f58;
    unsigned long f5c;
    unsigned long f60;                  // (param flags & 4) != 0
    char pad64[0x6c - 0x64];
    float f6c;
    float f70;
    char pad74[0x80 - 0x74];
    unsigned long f80;
    char pad84[0xe4 - 0x84];
    void* fe4;                          // K3D_material slot
};
struct EVE_tt_Track { char* f00; EVE_Dialog_* f04; char pad08[0x58]; };
struct EVE_ObjArr_ { unsigned long count; unsigned long* items; };
struct EVE_tt_ListParams { char pad00[0x1c]; EVE_ObjArr_* f1c; };
struct EVE_tt_Param { float f00; char pad04[2]; unsigned short flags6; char pad08[0x18 - 0x08]; float f18; };

struct EVE {
    static void DialogEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, EVE_tt_ListParams* lp,
                                 EVE_tt_Param* par, float f);
    static void DialogTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static unsigned long* DialogTrack_pu32_Load(EVE_tt_Track* tr, unsigned long* pu);
    static unsigned long* DialogEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                                unsigned long* pu, unsigned short* ps);
};

// ---- 801A7258 ----
unsigned long* EVE::DialogTrack_pu32_Load(EVE_tt_Track* tr, unsigned long* pu) {
    fn_80193C7C(tr);
    EVE_Dialog_* d = tr->f04;
    if (fn_8002CCDC((void**)&pu, 2, 0, 0) == 1) {
        d->f00 = fn_8002CCDC((void**)&pu, 2, 0, 0);
        d->f00 &= ~1ul;
        if (fn_8002CCDC((void**)&pu, 2, 0, 0) != 0) pu = LoadTrigger__3SCRFP15SCR_tt_Trigger_Pv(d->trig04, pu);
        unsigned long id = fn_8002CCDC((void**)&pu, 2, 0, 0);
        if (id != 0) fn_800312A4(id, (void**)&d->fe4, p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref, 0, 0);
    }
    return pu;
}

// ---- 801A7330 ----
unsigned long* EVE::DialogEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                          unsigned long* pu, unsigned short* ps) {
    unsigned long* cur = pu;
    cur = (unsigned long*)fn_8018A2FC(tr, idx, pu, ps);
    unsigned long* rec = (unsigned long*)(tr->f00 + (unsigned long)idx * 16);
    rec[2] = fn_8002CCDC((void**)&cur, 2, 0, 0);
    rec[1] = fn_8002CCDC((void**)&cur, 2, 0, 0);
    rec[3] = fn_8002CCDC((void**)&cur, 2, 0, 0);
    if (rec[3] > 0xffff) rec[3] = 0xffff;
    return cur;
}

// ---- 801A73EC ----
void EVE::DialogTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr) {
    EVE_Dialog_* d = tr->f04;
    if (d == 0) return;
    if (d->f00 & 1) return;
    ResolveTrigger__3SCRFP15SCR_tt_Trigger_UlPc(d->trig04, 0, 0);
    d->f00 |= 1;
}

// ---- 801A7448 ----
// NONMATCHING: 94.7% temporaries of the record and the lookup chain (register order, extra branch block)
void EVE::DialogEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, EVE_tt_ListParams* lp,
                           EVE_tt_Param* par, float f) {
    EVE_Dialog_* d = tr->f04;
    if (d == 0) return;
    if (d->f54 == 0) return;
    if (STR2_GetMaterial() == 0 && d->fe4 != 0) STR2_SetMaterial((K3D_material*)d->fe4);
    unsigned long* rec = (unsigned long*)fn_80196688(tr, idx);
    d->f58 = rec[2];
    d->f5c = rec[1];
    d->f60 = (par->flags6 & 4) != 0;
    d->f6c = par->f00;
    d->f70 = par->f18;
    unsigned long v = 0;
    if (lp->f1c != 0) {
        if (rec[3] < lp->f1c->count) v = lp->f1c->items[rec[3]];
        else v = 0;
    } else {
        v = 0;
    }
    if (v != 0) {
        d->f80 = v;
    } else {
        unsigned long a = LOA_pt_KeySearchRealAddress__FUlUl(rec[2], 0);
        if (a != 0) {
            unsigned long* e = pt_IDToTextID__3TXTFUlP16TXT_tt_TextLang_(rec[1], (void*)a);
            if (e == 0 || e[1] == 0) d->f80 = 0;
            else d->f80 = LOA_pt_KeySearchRealAddress__FUlUl(e[1], 0);
        }
    }
    *(unsigned long*)lbl_8054DDF0 = 0;
    memset((char*)lbl_8054DDF0 + 4, 0, 0x238);
    CallTrigger__3SCRFP15SCR_tt_Trigger_Ul(d->trig04, 1);
}

// ---- MorphContext: a target list (global, count 0x820) and two expression slots at +8 (stride 0x40C) ----
struct MorphSlot_ {
    float hdr[2];                       // +0x00 blend time and elapsed time
    unsigned long count;                // +0x08
    unsigned long values[0x80];         // +0x0C
    float weights[0x80];                // +0x20C
};

struct ACT_MorphExpression {
    virtual void v0();
    virtual unsigned long GetType() const;      // vtable 0x0C
    virtual void v2() const;
    virtual void v3() const;
    virtual MTH_tt_Curve* pt_GetChildCurve(unsigned long i) const;   // vtable 0x18
    char pad04[0x0c];
    unsigned long f10;                  // node: child count; target: value
    void* f14;                          // node: children (curve, expr); target: flag (0 = add)
};
struct ACT_MorphChild_ { MTH_tt_Curve* curve; ACT_MorphExpression* expr; };

class MorphContext {
public:
    MorphContext();
    void SaveTargets();
    void ApplyExpressions(float f);
    void ApplyTargetBlend(float w);
    void SetBlend(unsigned long ctx, unsigned long v);
    void TranslateExpressions(unsigned long ctx);
    void TranslateExpressionRec(const ACT_MorphExpression& e, float w);
    long b_AddTarget(unsigned long value, float weight);

    void* owner;                        // +0x000 (owner+0x24 = kit)
    unsigned long dirty;                // +0x004
    MorphSlot_ slot[2];                 // +0x008, stride 0x40C
    unsigned long gCount;               // +0x820
    unsigned long gValues[0x80];        // +0x824
    float gWeights[0x80];               // +0xA24
    unsigned long sCount;               // +0xC24 (saved)
    unsigned long sValues[0x80];        // +0xC28
    float sWeights[0x80];               // +0xE28
};

// ---- 801A75BC ----
MorphContext::MorphContext() {
    dirty = 1;
    gCount = 0;
    sCount = 0;
    for (unsigned long i = 0; i < 2; i++) {
        slot[i].count = 0;
        slot[i].hdr[0] = 0.0f;
        slot[i].hdr[1] = 0.0f;
        memset_generic(slot[i].values, -1, 0x200);
    }
    memset_generic(gValues, -1, 0x200);
    memset_generic(sValues, -1, 0x200);
}

// ---- 801A7674 ----
void MorphContext::SaveTargets() {
    sCount = gCount;
    if (sCount != 0) {
        memcpy(sValues, gValues, sCount * 4);
        memcpy(sWeights, gWeights, sCount * 4);
    }
}

// ---- 801A76D0 ----
void MorphContext::ApplyExpressions(float f) {
    for (unsigned long c = 0; c < 2; c++) {
        MorphSlot_* s = &slot[c];
        if (s->count == 0) continue;
        unsigned long old = gCount;
        TranslateExpressions(c);
        float ratio = 1.0f;
        if (s->hdr[1] > 0.0f) {
            s->hdr[0] = s->hdr[0] + f;
            if (s->hdr[0] >= s->hdr[1]) {
                s->hdr[0] = 0.0f;
                s->hdr[1] = 0.0f;
            } else {
                ratio = s->hdr[0] / s->hdr[1];
            }
        }
        if (ratio < 0.001f) return;
        for (unsigned long k = old; k < gCount; k++) {
            if (ratio < 0.999f) gWeights[k] *= ratio;
        }
    }
    // merge duplicate target values: running average of the weights, swap-with-last removal
    for (unsigned long i = 0; i < gCount; i++) {
        unsigned long j = i + 1;
        unsigned long n = 1;
        while (j < gCount) {
            if (gValues[j] == gValues[i]) {
                gWeights[i] = ((float)n * gWeights[i] + gWeights[j]) / (float)(n + 1);
                n++;
                gValues[j] = gValues[gCount - 1];
                gWeights[j] = gWeights[gCount - 1];
                gCount--;
            } else {
                j++;
            }
        }
    }
}

// ---- 801A78EC ----
// NONMATCHING: 99.2% clamp to [0,1] via two __fsel (logic verified); fsel/fsubs/frsp registers f2/f3/f4 differ
void MorphContext::ApplyTargetBlend(float w) {
    float a = (float)__fsel(w, w, 0.0);
    float t = (float)__fsel(1.0f - w, a, 1.0);
    float s = 1.0f - t;
    unsigned long n = gCount;
    for (unsigned long i = 0; i < n; i++) gWeights[i] *= s;
    for (unsigned long i = 0; i < sCount; i++) {
        unsigned long j = 0;
        while (j < n && gValues[j] != sValues[i]) j++;
        if (j < n) {
            gWeights[j] = t * sWeights[i] + gWeights[j];
        } else {
            b_AddTarget(sValues[i], t * sWeights[i]);
        }
    }
}

// ---- 801A7A0C ----
void MorphContext::SetBlend(unsigned long ctx, unsigned long v) {
    MorphSlot_* s = &slot[ctx];
    if (v == 0) {
        s->hdr[0] = 0.0f;
        s->hdr[1] = 0.0f;
    } else {
        float dur = (float)v / 60.0f;
        s->hdr[0] = s->hdr[0] * (s->hdr[1] / dur);
        s->hdr[1] = dur;
    }
}

// ---- 801A7A70 ----
void MorphContext::TranslateExpressions(unsigned long ctx) {
    if (*(void**)(*(char**)this + 0x24) == 0) return;
    MorphSlot_* s = &slot[ctx];
    for (unsigned long i = 0; i < s->count; i++) {
        void* kit = *(void**)(*(char**)this + 0x24);
        void* e = *(void**)((char*)kit + s->values[i] * 4 + 0x128);
        if (e == 0) return;
        TranslateExpressionRec(*(const ACT_MorphExpression*)e, s->weights[i]);
    }
}

// ---- 801A7B0C ----
void MorphContext::TranslateExpressionRec(const ACT_MorphExpression& e, float w) {
    switch (e.GetType()) {
    case 0:
        for (unsigned long i = 0; i < e.f10; i++) {
            MTH_tt_Curve* c = e.pt_GetChildCurve(i);
            float ww;
            if (c != 0) ww = MTH_f32_CurveInterpolate(c, w);
            else ww = w;
            TranslateExpressionRec(*((ACT_MorphChild_*)e.f14)[i].expr, ww);
        }
        break;
    case 2:
        if (e.f14 == 0) b_AddTarget(e.f10, w);
        break;
    default:
        fn_800068C0("[ACT]ERR5008: Can't set an expression that is a folder.\n");
        break;
    }
    dirty = 1;
}

// ---- 801A7C0C ----
long MorphContext::b_AddTarget(unsigned long value, float weight) {
    if (gCount == 0x80) {
        fn_800068C0("[ACT]ERR5009: Maximum number of targets is reached.\n");
        return 0;
    }
    gValues[gCount] = value;
    gWeights[gCount] = weight;
    gCount = gCount + 1;
    return 1;
}
