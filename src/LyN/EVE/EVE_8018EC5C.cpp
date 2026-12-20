// Script API / event (EVE) morphing, rotation, scale and script-track helpers, packet D0515, 0x8018EC5C-0x8019116C.
#include "LyN/lyn.h"

struct MTH_tt_Curve;
struct MTH_tt_Quaternion { float x, y, z, w; };
struct MTH_tt_Quaternion48;
struct MTH_tt_Matrix33 { float m[3][3]; };
struct EVE_tt_LoadCtx { char pad00[8]; unsigned long flags8; char pad0c[8]; unsigned long ver14; };
struct MTH_tt_TrMatrix { char pad0[0x40]; MTH_tt_Matrix44 m40; char pad80[0x10]; };
struct EVE_tt_ListTracks;
struct EVE_tt_INTevent;
struct OBJ;
struct EVE_tt_ListParams { char pad00[0x10]; unsigned long u10; };
struct EVE_tt_BaseEvent { char pad0[0x1c]; };
struct MorphContext;
struct EVE_tt_Modifier {
    char pad00[0x0a];
    unsigned short typeA;        // +0x0A
    char pad0c[0xe4 - 0x0c];
    MorphContext* ctxE4;         // +0xE4 morph expression context
};
struct EVE_tt_Param {
    float f00;
    unsigned short u4;           // +0x04
    unsigned short u6;           // +0x06
    OBJ* obj8;                   // +0x08
    EVE_tt_Modifier* c0c;        // +0x0C
    char pad10[8];
    float f18;                   // +0x18
};
struct EVE_tt_Track {            // stride 0x20
    char* items;                 // +0x00 event array
    char* data4;                 // +0x04 data block (quaternion / vector streams)
    unsigned short count8;       // +0x08
    unsigned short flagsA;       // +0x0A
    unsigned char kindC;         // +0x0C
    unsigned char pad0d;
    unsigned char chanE;         // +0x0E
    char pad0f[0x14 - 0x0f];
    unsigned long u14;           // +0x14
    unsigned long u18;           // +0x18
    unsigned short u1c;          // +0x1C
    char pad1e[2];
};
// Morphing event: stride 0x40 in the track item array.
struct EVE_tt_MORPHevent {
    char pad0[4];
    unsigned long ids4[6];       // +0x04 expression ids (0xFFFFFFFF = unused)
    float w1c[6];                // +0x1C expression weights
    float f34;                   // +0x34
    float f38;                   // +0x38
    MTH_tt_Curve* curve;         // +0x3C
};
// Morph expression context: ids at +0x14 (count at +0x10), weights at +0x214.
struct MorphContext {
    void b_AddExpression(unsigned long a, unsigned long b, float f);
    char pad0[0x10];
    unsigned long n10;           // +0x10
    unsigned long ids14[128];    // +0x14
    float w214[128];             // +0x214
};

float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void* memset_generic(void* p, int c, unsigned long n);

struct K3D_VisualInstance;
struct MORPH_tt_Instance { char pad0[0x408]; float f408; };
struct EVE_OBJ8 { char pad0[4]; unsigned long u4; };
struct OBJ {
    char pad0[8];
    EVE_OBJ8* p8;                // +0x08
    char pad0c[0xc];
    unsigned long u18;           // +0x18
    void SetLocalMatrixRotation(const MTH_tt_Matrix44* m);
    void SetLocalMatrixScale(const MTH_tt_Matrix44* m);
    void SetMatrixScale(const MTH_tt_Matrix44* m, unsigned long a, unsigned long b);
};
extern "C" unsigned short fn_80088C34(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev);
extern "C" void* fn_80196688(EVE_tt_Track* tr, unsigned short idx);
extern "C" MTH_tt_Quaternion* fn_8018F760(EVE_tt_Track* tr, unsigned short idx);
extern "C" void fn_8018A448(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev);
extern "C" void fn_8018E5B8(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_BaseEvent* ev);
extern "C" void fn_8018E620(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_BaseEvent* ev,
                            MTH_tt_TrMatrix* out);
extern "C" void fn_8018F65C(EVE_tt_Track* tr, unsigned short u, MTH_tt_Quaternion* q);
extern "C" MTH_tt_Quaternion* fn_8018F578(EVE_tt_Track* tr, unsigned short u);
extern "C" void fn_8018F940(EVE_tt_Track* tr, unsigned short u, MTH_tt_Quaternion* q);
extern "C" MTH_tt_Quaternion* fn_8018F760(EVE_tt_Track* tr, unsigned short u);
extern "C" void fn_8010FF28(OBJ* o, const MTH_tt_Matrix44* m, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80039E34(MTH_tt_Quaternion* dst, const void* src);
extern "C" void fn_8018FEAC(MTH_tt_Quaternion* q, float a, float b, float c, float d);
extern "C" float fn_80085FD0(float a, float b, float t);
extern "C" void fn_8003A818(MTH_tt_Matrix44* d, const MTH_tt_TrMatrix* s);
extern "C" void fn_80190380(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Matrix33* out);
extern "C" void fn_801906BC(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, unsigned short idx, MTH_tt_Matrix33* out);
extern "C" MTH_tt_Matrix33* fn_8019029C(EVE_tt_Track* tr, unsigned short idx);
extern "C" MTH_tt_Matrix33* fn_80190520(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, unsigned short idx);
void MTH_Matrix33Copy(MTH_tt_Matrix33* d, const MTH_tt_Matrix33* s);
extern "C" unsigned long* fn_8018DCE8(struct EVE_tt_LoadCtx* ctx, EVE_tt_Track* tr, unsigned long idx,
                                      unsigned long* cur, unsigned short* ps);
extern "C" unsigned long fn_8002CD98(unsigned long** cur, long n, long a);
extern "C" long fn_8002CC1C(unsigned long** cur, long n, long a);
extern "C" void fn_8002D0AC(void* dst, unsigned long** cur, long n, long b);
extern "C" float fn_8002CE54(unsigned long** cur, long n, long a);
extern "C" void fn_8002D55C(void* dst, unsigned long** cur, long n, long b);
extern "C" void fn_8002D8E4(void* dst, unsigned long** cur, long n, long type, long flags);
extern "C" void fn_80017540(void* v, float x, float y, float z);
extern float lbl_8054F098;
extern float lbl_8054F0DC;
extern char lbl_804A807C[0x480];   // engine heap (alloc fn_800400DC, free fn_800403C4)
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void* fn_802CC540(long which);
extern "C" unsigned long fn_8002CCDC(unsigned long** s, unsigned long n, unsigned long a, unsigned long b);
extern "C" void fn_8002D9B8(void* dst, unsigned long** s, long n, long type, long flags);
extern "C" unsigned long* fn_8018A2FC(EVE_tt_Track* tr, unsigned short idx, unsigned long* cur, unsigned short* ps);
extern "C" void fn_800403C4(void* heap, void* p);
// Script track item (stride 8): p0 unused here, p4 = heap block {count, data...}.
struct EVE_tt_SItem { unsigned long* p0; unsigned long* p4; };
struct SCR_tt_Model;
struct SCR {
    static void ResolveNodes(unsigned long* a, SCR_tt_Model* m, unsigned long u);
};
extern "C" void fn_8003A4CC(void* dst, short* v);
short Priv_Readi16(void** p, unsigned char n, const char* c);
extern long lbl_8054DF90;
extern float lbl_804BEB78[4];
extern "C" void fn_8003A260(MTH_tt_Quaternion* dst, const void* src);
void MTH_QuaternionUncompress48(MTH_tt_Quaternion* q, const MTH_tt_Quaternion48* c);
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* q);
void MTH_QuaternionBlend(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* v,
                       const MTH_tt_Matrix44* b);

struct SKL {
    void SetMorphTargets(unsigned long* ids, float* weights, unsigned long n);
    void SetMorphFactor(float f);
};
class GOM_morph {
public:
    void* pt_SearchInstance(K3D_VisualInstance* vi, unsigned long* out);
    void SetTargetListEx(MORPH_tt_Instance* m, unsigned long* targets, float* weights, unsigned long n);
};

struct EVE {
    static void MorphingEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_BaseEvent* ev,
                                   EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void MorphingEvent_PlayAct(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                      EVE_tt_MORPHevent* ev, float t);
    static void MorphingEvent_PlayVertex(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                         EVE_tt_MORPHevent* ev, float t);
    static void MorphingEvent_PlayBone(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                       EVE_tt_MORPHevent* ev, float t);
    static void* MorphingEvent_po_GetModifier(EVE_tt_Param* p, EVE_tt_Track* tr);
    static float InterpEvent_f32_EvaluateTime(EVE_tt_INTevent* ev, EVE_tt_Param* p);
    static void ScriptEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void ScriptTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void ScriptEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void RotationEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp,
                                   EVE_tt_Param* p, MTH_tt_TrMatrix* out);
    static void ScaleEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp,
                                EVE_tt_Param* p, MTH_tt_TrMatrix* out);
};

// ---- 8018EC5C ----
void EVE::MorphingEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_BaseEvent* evb,
                             EVE_tt_ListParams* lp, EVE_tt_Param* p) {
    if (p->c0c == 0) return;
    EVE_tt_MORPHevent* ev = (EVE_tt_MORPHevent*)evb;
    float span = p->f18;
    float t = 0.0f;
    float num = p->f00;
    if (span > 0.0f) t = num / span;
    if (t <= ev->f38) {
        t = 0.0f;
    } else {
        if (ev->f38 > 0.0f) t = (t - ev->f38) / (1.0f - ev->f38);
        if (ev->curve) {
            *(float*)((char*)ev->curve + 0x8) = 0.0f;
            *(float*)((char*)ev->curve + 0x0) = 0.0f;
            *(float*)((char*)ev->curve + 0xc) = 1.0f;
            *(float*)((char*)ev->curve + 0x4) = 1.0f;
            t = MTH_f32_CurveInterpolate(ev->curve, t);
        }
    }
    switch (p->c0c->typeA) {
    case 0xf:
        EVE::MorphingEvent_PlayAct(lp, tr, p, ev, t);
        break;
    case 3:
        EVE::MorphingEvent_PlayVertex(lp, tr, p, ev, t);
        break;
    case 6:
        EVE::MorphingEvent_PlayBone(lp, tr, p, ev, t);
        break;
    default:
        fn_800068C0("[EVE]ERR5025: Wrong modifier type in param.\n");
        break;
    }
}

// ---- 8018EDA4 ----
// NONMATCHING: 97% register allocation of the two expression loops (target keeps the modifier and ctx in r29/r31); logic verified
void EVE::MorphingEvent_PlayAct(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                EVE_tt_MORPHevent* ev, float t) {
    EVE_tt_MORPHevent* next;
    if (p->u4 == tr->count8 - 2) {
        if (tr->flagsA & 0x200) next = (EVE_tt_MORPHevent*)tr->items;
        else next = ev;
    } else {
        next = ev + 1;
    }
    EVE_tt_Modifier* mod = p->c0c;
    MorphContext* ctx = mod->ctxE4;
    float w = ev->f34 * (1.0f - t);
    for (unsigned long k = 0; k < 6; k++) {
        if (ev->ids4[k] != 0xFFFFFFFF) ctx->b_AddExpression(0, ev->ids4[k], w * ev->w1c[k]);
    }
    w = next->f34 * t;
    unsigned long n = mod->ctxE4->n10;
    for (unsigned long k = 0; k < 6; k++) {
        if (next->ids4[k] != 0xFFFFFFFF) {
            unsigned long i = 0;
            while (i < n && ctx->ids14[i] != next->ids4[k]) i++;
            if (i == n) ctx->b_AddExpression(0, next->ids4[k], w * next->w1c[k]);
            else ctx->w214[i] = w * next->w1c[k] + ctx->w214[i];
        }
    }
}

// ---- 8018EF34 ----
// NONMATCHING: 98% register allocation of the search loop (target keeps the count snapshot in r12); logic verified
void EVE::MorphingEvent_PlayVertex(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                   EVE_tt_MORPHevent* ev, float t) {
    GOM_morph* gom = (GOM_morph*)EVE::MorphingEvent_po_GetModifier(p, tr);
    if (gom == 0) return;
    MORPH_tt_Instance* inst = (MORPH_tt_Instance*)gom->pt_SearchInstance((K3D_VisualInstance*)((char*)p->c0c + 0x20), 0);
    if (inst == 0) return;
    EVE_tt_MORPHevent* next;
    if (p->u4 == tr->count8 - 2) {
        if (tr->flagsA & 0x200) next = (EVE_tt_MORPHevent*)tr->items;
        else next = ev;
    } else {
        next = ev + 1;
    }
    unsigned long ids[12];
    float ws[12];
    memset_generic(ids, -1, 0x30);
    unsigned long n = 0;
    float w = ev->f34 * (1.0f - t);
    for (unsigned long k = 0; k < 6; k++) {
        if (ev->ids4[k] != 0xFFFFFFFF) {
            ids[n] = ev->ids4[k];
            ws[n] = w * ev->w1c[k];
            n++;
        }
    }
    unsigned long n1 = n;
    w = next->f34 * t;
    for (unsigned long k = 0; k < 6; k++) {
        if (next->ids4[k] != 0xFFFFFFFF) {
            unsigned long j = 0;
            while (j < n1 && ids[j] != next->ids4[k]) j++;
            if (j == n1) {
                unsigned long m = n;
                n++;
                ids[m] = next->ids4[k];
                ws[m] = w * next->w1c[k];
            } else {
                ws[j] = w * next->w1c[k] + ws[j];
            }
        }
    }
    gom->SetTargetListEx(inst, ids, ws, 12);
    inst->f408 = 1.0f;
}

// ---- 8018F120 ----
// NONMATCHING: 98% register allocation of the search loop; logic verified. The blended arrays are built, but SKL receives ev+4 / ev+0x1c as the asm does
// The blended arrays are built in ids/ws as in PlayVertex, but the call hands SKL the event's own arrays (ev+4, ev+0x1c).
void EVE::MorphingEvent_PlayBone(EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                                 EVE_tt_MORPHevent* ev, float t) {
    EVE_tt_MORPHevent* next;
    if (p->u4 == tr->count8 - 2) {
        if (tr->flagsA & 0x200) next = (EVE_tt_MORPHevent*)tr->items;
        else next = ev;
    } else {
        next = ev + 1;
    }
    unsigned long ids[12];
    float ws[12];
    memset_generic(ids, -1, 0x30);
    unsigned long n = 0;
    float w = ev->f34 * (1.0f - t);
    for (unsigned long k = 0; k < 6; k++) {
        if (ev->ids4[k] != 0xFFFFFFFF) {
            ids[n] = ev->ids4[k];
            ws[n] = w * ev->w1c[k];
            n++;
        }
    }
    unsigned long n1 = n;
    w = next->f34 * t;
    for (unsigned long k = 0; k < 6; k++) {
        if (next->ids4[k] != 0xFFFFFFFF) {
            unsigned long j = 0;
            while (j < n1 && ids[j] != next->ids4[k]) j++;
            if (j == n1) {
                unsigned long m = n;
                n++;
                ids[m] = next->ids4[k];
                ws[m] = w * next->w1c[k];
            } else {
                ws[j] = w * next->w1c[k] + ws[j];
            }
        }
    }
    SKL* skl = (SKL*)p->c0c;
    skl->SetMorphTargets(ev->ids4, ev->w1c, 12);
    skl->SetMorphFactor(1.0f);
}

// ---- 8018F2DC ----
void EVE::RotationEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p,
                             MTH_tt_TrMatrix* out) {
    MTH_tt_TrMatrix tm;
    MTH_tt_Matrix44 m68;
    MTH_tt_Matrix44 m28;
    MTH_tt_Quaternion qa;
    MTH_tt_Quaternion qb;
    unsigned short flags = fn_80088C34(tr, ev);
    fn_8018A448(tr, ev);
    if ((flags & 2) != 0) return;
    OBJ* obj = p->obj8;
    if (tr->flagsA & 0x800) fn_8018E5B8(lp, tr, p, ev);
    if (((flags & 0x200) != 0 && p->f00 > 0.0000001f) || ((flags & 0x4000) != 0 && p->f00 < 0.0000001f)) {
        lp->u10 = 1;
        obj->u18 |= 8;
    }
    MTH_tt_Quaternion* a;
    MTH_tt_Quaternion* b;
    if (tr->u18 & 0x0F000000) {
        fn_8018F65C(tr, p->u4, &qa);
        a = &qa;
    } else {
        a = fn_8018F578(tr, p->u4);
    }
    if (tr->u18 & 0x0F000000) {
        fn_8018F940(tr, p->u4, &qb);
        b = &qb;
    } else {
        b = fn_8018F760(tr, p->u4);
    }
    if (b == 0) {
        MTH_QuaternionToMatrix44(&m68, a);
    } else {
        float d = p->f18;
        float t = 0.0f;
        if (d) {
            if (flags & 0x100) t = EVE::InterpEvent_f32_EvaluateTime((EVE_tt_INTevent*)ev, p);
            else t = p->f00 / d;
        }
        if (t < 0.0001f) {
            MTH_QuaternionToMatrix44(&m68, a);
        } else if (t > 0.9999f) {
            MTH_QuaternionToMatrix44(&m68, b);
        } else {
            MTH_QuaternionBlend(&m68, a, b, t);
        }
    }
    if ((tr->flagsA & 0x800) != 0 && out == 0) {
        obj->SetLocalMatrixRotation(&m68);
        return;
    }
    if (out == 0) {
        fn_8018E620(lp, tr, p, ev, &tm);
    } else if ((MTH_tt_TrMatrix*)&tm != out) {
        memcpy(&tm, out, 0x90);
    }
    MTH_Matrix33MulTr(&m28, &m68, (const MTH_tt_Vector3*)&m68.m[3][0], &tm.m40);
    if (obj->p8 != 0 && obj->p8->u4 != 0) {
        obj->SetLocalMatrixRotation(&m28);
        return;
    }
    fn_8010FF28(obj, &m28, 1, 1);
}

// ---- 8018F578 ----
extern "C" MTH_tt_Quaternion* fn_8018F578(EVE_tt_Track* tr, unsigned short idx) {
    char* item = (char*)fn_80196688(tr, idx);
    if (fn_80088C34(tr, (EVE_tt_BaseEvent*)item) & 2) return 0;
    if (tr->u18 & 0x08000000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 8);
    if (tr->u18 & 0x04000000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 6);
    if (tr->u18 & 0x02000000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 4);
    if (tr->u18 & 0x20000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 0x10);
    return (MTH_tt_Quaternion*)(item + 8);
}

// ---- 8018F65C ----
extern "C" void fn_8018F65C(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Quaternion* out) {
    if (out == 0) return;
    if (tr->u18 & 0x08000000) {
        MTH_tt_Quaternion* r = fn_8018F578(tr, idx);
        if (r != 0) {
            fn_80039E34(out, r);
            return;
        }
    } else if (tr->u18 & 0x04000000) {
        MTH_tt_Quaternion* r = fn_8018F578(tr, idx);
        if (r != 0) {
            MTH_QuaternionUncompress48(out, (const MTH_tt_Quaternion48*)r);
            return;
        }
    } else if (tr->u18 & 0x02000000) {
        MTH_tt_Quaternion* r = fn_8018F578(tr, idx);
        if (r != 0) {
            fn_8003A260(out, r);
            return;
        }
    } else {
        MTH_tt_Quaternion* r = fn_8018F578(tr, idx);
        if (r != 0) {
            out->x = r->x;
            out->y = r->y;
            out->z = r->z;
            out->w = r->w;
            return;
        }
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
}

// ---- 8018F760 ----
// Track item header: flags at +0x0A, pointer at +0x0C, flags at +0x1A, pointer at +0x1C.
struct EVE_tt_ItemHdr {
    char pad0[0x0a];
    unsigned short fA;
    void* pC;
    char pad10[0x0a];
    unsigned short f1A;
    void* p1C;
};
extern "C" MTH_tt_Quaternion* fn_8018F760(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_ItemHdr* item = (EVE_tt_ItemHdr*)fn_80196688(tr, idx);
    unsigned short flags = fn_80088C34(tr, (EVE_tt_BaseEvent*)item);
    if (flags & 0x10) return 0;
    if (flags & 2) return 0;
    if (idx == tr->count8 - 2) {
        if (tr->u18 & 0x08000000) return (MTH_tt_Quaternion*)tr->data4;
        if (tr->u18 & 0x04000000) return (MTH_tt_Quaternion*)tr->data4;
        if (tr->u18 & 0x02000000) return (MTH_tt_Quaternion*)tr->data4;
        if (tr->u18 & 0x20000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 0x10 + 0x10);
        return (MTH_tt_Quaternion*)(tr->items + 8);
    }
    if (tr->u18 & 0x20000) {
        if (!(tr->u18 & 0x80000000) && (item->fA & 0x80)) return (MTH_tt_Quaternion*)((char*)item->pC + 8);
        if (tr->u18 & 0x08000000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 8 + 8);
        if (tr->u18 & 0x04000000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 6 + 6);
        if (tr->u18 & 0x02000000) return (MTH_tt_Quaternion*)(tr->data4 + idx * 4 + 4);
        return (MTH_tt_Quaternion*)(tr->data4 + idx * 0x10 + 0x10);
    }
    if (item->f1A & 2) return 0;
    if (item->f1A & 0x80) return (MTH_tt_Quaternion*)((char*)item->p1C + 8);
    return (MTH_tt_Quaternion*)((char*)item + 0x20);
}

// ---- 8018F940 ----
extern "C" void fn_8018F940(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Quaternion* out) {
    if (out == 0) return;
    if (tr->u18 & 0x08000000) {
        MTH_tt_Quaternion* r = fn_8018F760(tr, idx);
        if (r != 0) {
            fn_80039E34(out, r);
            return;
        }
    } else if (tr->u18 & 0x04000000) {
        MTH_tt_Quaternion* r = fn_8018F760(tr, idx);
        if (r != 0) {
            MTH_QuaternionUncompress48(out, (const MTH_tt_Quaternion48*)r);
            return;
        }
    } else if (tr->u18 & 0x02000000) {
        MTH_tt_Quaternion* r = fn_8018F760(tr, idx);
        if (r != 0) {
            fn_8003A260(out, r);
            return;
        }
    } else {
        MTH_tt_Quaternion* r = fn_8018F760(tr, idx);
        if (r != 0) {
            out->x = r->x;
            out->y = r->y;
            out->z = r->z;
            out->w = r->w;
            return;
        }
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
}

// ---- 8018FA44 ----
// NONMATCHING: 99% register allocation of the cursor readers; logic verified
// Script-track item loader: reads the item's values from the stream cursor *sp8 (advanced by each reader).
extern "C" unsigned long* fn_8018FA44(EVE_tt_LoadCtx* ctx, EVE_tt_Track* tr, unsigned short idx,
                                      unsigned long* cur, unsigned short* ps) {
    unsigned long* sp8 = cur;
    long first = 0;
    if ((ctx->flags8 & 8) != 0 && (long)idx == (long)tr->count8 - 1) first = 1;
    sp8 = fn_8018DCE8(ctx, tr, idx, cur, ps);
    if (first != 0 && ctx->ver14 >= 0xD) return sp8;
    if (tr->u18 & 0x20000) {
        MTH_tt_Quaternion* p31 = 0;
        unsigned long* p30 = 0;
        short* p29 = 0;
        unsigned long* p28 = 0;
        unsigned short fl = fn_80088C34(tr, (EVE_tt_BaseEvent*)fn_80196688(tr, idx));
        unsigned long u = tr->u18;
        if (u & 0x08000000) {
            p30 = (unsigned long*)(tr->data4 + idx * 8);
        } else if (u & 0x04000000) {
            p29 = (short*)(tr->data4 + idx * 6);
        } else {
            if (u & 0x02000000) p28 = (unsigned long*)(tr->data4 + idx * 4);
            else p31 = (MTH_tt_Quaternion*)(tr->data4 + idx * 0x10);
        }
        if (fl & 0x800) {
            if (u & 0x08000000) {
                p30[0] = 0xC8000080;
                p30[1] = 0x80000;
            } else if (u & 0x04000000) {
                p29[0] = -0x4000;
                p29[1] = -0x4000;
                p29[2] = 0x4000;
            } else if (u & 0x02000000) {
                *p28 = 0xE0080200;
            } else {
                fn_8018FEAC(p31, 0.0f, 0.0f, 0.0f, 1.0f);
            }
        } else if (u & 0x08000000) {
            p30[0] = fn_8002CD98(&sp8, 2, 0);
            p30[1] = fn_8002CD98(&sp8, 2, 0);
        } else {
            unsigned long t4 = u & 0x04000000;
            if (t4 != 0 || (fl & 0x400) != 0) {
                if (t4 != 0) {
                    p29[0] = Priv_Readi16((void**)&sp8, 2, 0);
                    p29[1] = Priv_Readi16((void**)&sp8, 2, 0);
                    p29[2] = Priv_Readi16((void**)&sp8, 2, 0);
                } else {
                    short q[3];
                    q[0] = fn_8002CC1C(&sp8, 2, 0);
                    q[1] = fn_8002CC1C(&sp8, 2, 0);
                    q[2] = fn_8002CC1C(&sp8, 2, 0);
                    MTH_QuaternionUncompress48(p31, (const MTH_tt_Quaternion48*)q);
                }
                lbl_8054DF90 += 1;
            } else if (u & 0x02000000) {
                *p28 = fn_8002CD98(&sp8, 2, 0);
            } else {
                fn_8002D0AC(p31, &sp8, 2, 0);
            }
        }
    } else {
        char* item = (char*)fn_80196688(tr, idx);
        unsigned long ver = ctx->ver14;
        if (ver <= 6) {
            register float* src = lbl_804BEB78;
            register float* dst = (float*)(item + 8);
            asm {
                psq_l f0, 8(src), 0, 0;
                psq_l f1, 0(src), 0, 0;
                psq_st f1, 0(dst), 0, 0;
                psq_st f0, 8(dst), 0, 0;
            }
        } else {
            unsigned short u2 = *(unsigned short*)(item + 2);
            if (u2 & 0x800) {
                fn_8018FEAC((MTH_tt_Quaternion*)(item + 8), 0.0f, 0.0f, 0.0f, 1.0f);
            } else if (u2 & 0x400) {
                if (ver >= 0xE) {
                    short q[3];
                    q[0] = fn_8002CC1C(&sp8, 2, 0);
                    q[1] = fn_8002CC1C(&sp8, 2, 0);
                    q[2] = fn_8002CC1C(&sp8, 2, 0);
                    MTH_QuaternionUncompress48((MTH_tt_Quaternion*)(item + 8), (const MTH_tt_Quaternion48*)q);
                } else {
                    short v[3];
                    v[0] = fn_8002CC1C(&sp8, 2, 0);
                    v[1] = fn_8002CC1C(&sp8, 2, 0);
                    v[2] = fn_8002CC1C(&sp8, 2, 0);
                    fn_8003A4CC(item + 8, v);
                }
            } else {
                fn_8002D0AC(item + 8, &sp8, 2, 0);
            }
        }
        if (ctx->ver14 <= 9) {
            unsigned short w = *(unsigned short*)(item + 2);
            if (w & 0x200) *(unsigned short*)(item + 2) = (unsigned short)(w | 0x4200);
        }
    }
    return sp8;
}

// ---- 8018FEAC ----
extern "C" void fn_8018FEAC(MTH_tt_Quaternion* q, float a, float b, float c, float d) {
    q->x = a;
    q->y = b;
    q->z = c;
    q->w = d;
}

// ---- 8018FEC0 ----
// The 3x3 to 4x4 expansion is paired-single asm (hand-written in the original), the 3x3 lerp is unrolled
void EVE::ScaleEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p,
                          MTH_tt_TrMatrix* out) {
    unsigned short flags = fn_80088C34(tr, ev);
    fn_8018A448(tr, ev);
    if ((flags & 2) != 0) return;
    OBJ* obj = p->obj8;
    if (obj == 0) return;
    if (tr->flagsA & 0x800) fn_8018E5B8(lp, tr, p, ev);
    if (((flags & 0x200) != 0 && p->f00 > 0.0000001f) || ((flags & 0x4000) != 0 && p->f00 < 0.0000001f)) {
        lp->u10 = 1;
        obj->u18 |= 8;
    }
    MTH_tt_TrMatrix tm;
    MTH_tt_Matrix33 sp110;
    MTH_tt_Matrix33 spEC;
    MTH_tt_Matrix33 c8;
    MTH_tt_Matrix44 m88;
    MTH_tt_Matrix44 m48;
    MTH_tt_Matrix44 m8;
    MTH_tt_Matrix33* a;
    MTH_tt_Matrix33* b;
    if (tr->u18 & 0x0E000000) {
        fn_80190380(tr, p->u4, &sp110);
        a = &sp110;
        fn_801906BC(tr, ev, p->u4, &spEC);
        b = &spEC;
    } else {
        a = fn_8019029C(tr, p->u4);
        b = fn_80190520(tr, ev, p->u4);
    }
    if (b == 0) {
        MTH_Matrix33Copy(&c8, a);
    } else {
        float t;
        float d = p->f18;
        if (d) {
            if (flags & 0x100) t = EVE::InterpEvent_f32_EvaluateTime((EVE_tt_INTevent*)ev, p);
            else t = p->f00 / d;
        } else t = 0.0f;
        if (t < 0.0001f) {
            MTH_Matrix33Copy(&c8, a);
        } else if (t > 0.9999f) {
            MTH_Matrix33Copy(&c8, b);
        } else {
            float* f9 = &c8.m[0][0];
            const float* fa = &a->m[0][0];
            const float* fb = &b->m[0][0];
            f9[0] = fn_80085FD0(fa[0], fb[0], t);
            f9[1] = fn_80085FD0(fa[1], fb[1], t);
            f9[2] = fn_80085FD0(fa[2], fb[2], t);
            f9[3] = fn_80085FD0(fa[3], fb[3], t);
            f9[4] = fn_80085FD0(fa[4], fb[4], t);
            f9[5] = fn_80085FD0(fa[5], fb[5], t);
            f9[6] = fn_80085FD0(fa[6], fb[6], t);
            f9[7] = fn_80085FD0(fa[7], fb[7], t);
            f9[8] = fn_80085FD0(fa[8], fb[8], t);
        }
    }
    // 3x3 -> 4x4 with a unit last row and column (paired-single expansion)
    {
        register float* src = &c8.m[0][0];
        register float* dst = &m48.m[0][0];
        register float w0, w1, w2, w3, w4, w5, w6, w7;
        asm {
            psq_l w6, 0(src), 0, 0;
            psq_l w4, 12(src), 0, 0;
            ps_sub w7, w6, w6;
            psq_l w2, 8(src), 1, 0;
            psq_l w1, 20(src), 1, 0;
            psq_l w0, 32(src), 1, 0;
            ps_merge00 w5, w2, w7;
            psq_l w2, 24(src), 0, 0;
            ps_merge00 w3, w1, w7;
            ps_merge00 w1, w0, w7;
            ps_merge01 w0, w7, w0;
            psq_st w6, 0(dst), 0, 0;
            psq_st w5, 8(dst), 0, 0;
            psq_st w4, 16(dst), 0, 0;
            psq_st w3, 24(dst), 0, 0;
            psq_st w2, 32(dst), 0, 0;
            psq_st w1, 40(dst), 0, 0;
            psq_st w7, 48(dst), 0, 0;
            psq_st w0, 56(dst), 0, 0;
        }
    }
    if ((tr->flagsA & 0x800) != 0 && out == 0) {
        obj->SetLocalMatrixScale(&m48);
        return;
    }
    if (out == 0) {
        fn_8018E620(lp, tr, p, ev, &tm);
    } else if ((MTH_tt_TrMatrix*)&tm != out) {
        memcpy(&tm, out, 0x90);
    }
    fn_8003A818(&m8, &tm);
    MTH_Matrix33MulTr(&m88, &m48, (const MTH_tt_Vector3*)&m48.m[3][0], &m8);
    if (obj->p8 != 0 && obj->p8->u4 != 0) {
        obj->SetLocalMatrixScale(&m88);
        return;
    }
    obj->SetMatrixScale(&m88, 1, 1);
}

// ---- 80190270 ----
void MTH_Matrix33Copy(MTH_tt_Matrix33* d, const MTH_tt_Matrix33* s) {
    register MTH_tt_Matrix33* _d = d;
    register const MTH_tt_Matrix33* _s = s;
    asm {
        psq_l f0, 0(_s), 0, 0;
        psq_l f1, 8(_s), 0, 0;
        psq_st f0, 0(_d), 0, 0;
        psq_l f2, 16(_s), 0, 0;
        psq_st f1, 8(_d), 0, 0;
        psq_l f0, 24(_s), 0, 0;
        psq_l f1, 32(_s), 1, 0;
        psq_st f2, 16(_d), 0, 0;
        psq_st f0, 24(_d), 0, 0;
        psq_st f1, 32(_d), 1, 0;
    }
}

// ---- 8019029C ----
extern "C" MTH_tt_Matrix33* fn_8019029C(EVE_tt_Track* tr, unsigned short idx) {
    char* item = (char*)fn_80196688(tr, idx);
    unsigned short fl = fn_80088C34(tr, (EVE_tt_BaseEvent*)item);
    if (tr->u18 & 0x02000000) return (MTH_tt_Matrix33*)(tr->data4 + idx * 6);
    if (tr->u18 & 0x04000000) return (MTH_tt_Matrix33*)(tr->data4 + idx * 0xc);
    if (tr->u18 & 0x08000000) return (MTH_tt_Matrix33*)(tr->data4 + idx * 0x12);
    if (tr->u18 & 0x20000) {
        if (fl & 2) return 0;
        return (MTH_tt_Matrix33*)(tr->data4 + idx * 0x24);
    }
    return (MTH_tt_Matrix33*)(item + 8);
}

// ---- 80190380 ----
// paired-single load of the packed scale (qr6) into a 3-float temp
extern "C" void fn_801904D0(MTH_tt_Matrix33* m);
extern "C" void fn_801904F4(MTH_tt_Matrix33* d, const void* s);
extern "C" void fn_80190380(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Matrix33* out) {
    if (out == 0) return;
    unsigned long u = tr->u18;
    if (u & 0x02000000) {
        const void* src = fn_8019029C(tr, idx);
        if (src == 0) goto identity;
        float tmp[3];
        register const void* qsrc = src;
        register float* tp = tmp;
        register float q;
        asm {
            psq_l q, 0(qsrc), 0, 6;
            psq_st q, 0(tp), 0, 0;
            psq_l q, 4(qsrc), 1, 6;
            psq_st q, 8(tp), 1, 0;
        }
        fn_801904D0(out);
        out->m[0][0] = tmp[0] + 1.0f;
        out->m[1][1] = tmp[1] + 1.0f;
        out->m[2][2] = tmp[2] + 1.0f;
        return;
    }
    if (u & 0x04000000) {
        const float* src = (const float*)fn_8019029C(tr, idx);
        if (src == 0) goto identity;
        fn_801904D0(out);
        out->m[0][0] = src[0];
        out->m[1][1] = src[1];
        out->m[2][2] = src[2];
        return;
    }
    if (u & 0x08000000) {
        const void* src = fn_8019029C(tr, idx);
        if (src == 0) goto identity;
        fn_801904F4(out, src);
        out->m[0][0] += 1.0f;
        out->m[1][1] += 1.0f;
        out->m[2][2] += 1.0f;
        return;
    }
    if (fn_8019029C(tr, idx) != 0) return;
identity:
    fn_801904D0(out);
}

// ---- 801904D0 ----
// Identity 3x3 (1 0 0 / 0 1 0 / 0 0 1) written as paired singles.
extern "C" void fn_801904D0(MTH_tt_Matrix33* m) {
    register MTH_tt_Matrix33* _m = m;
    register float o = 1.0f;
    register float z = 0.0f;
    register float oz;
    asm {
        psq_st z, 8(_m), 0, 0;
        ps_merge01 oz, o, z;
        psq_st z, 24(_m), 0, 0;
        psq_st oz, 0(_m), 0, 0;
        psq_st oz, 16(_m), 0, 0;
        psq_st oz, 32(_m), 1, 0;
    }
}

// ---- 801904F4 ----
// Copies a 3x3 block of quantized values (GQR 6) into the float matrix.
extern "C" void fn_801904F4(MTH_tt_Matrix33* d, const void* s) {
    register MTH_tt_Matrix33* _d = d;
    register const void* _s = s;
    asm {
        psq_l f0, 0(_s), 0, 6;
        psq_l f1, 4(_s), 0, 6;
        psq_l f2, 8(_s), 0, 6;
        psq_l f3, 12(_s), 0, 6;
        psq_l f4, 16(_s), 1, 6;
        psq_st f0, 0(_d), 0, 0;
        psq_st f1, 8(_d), 0, 0;
        psq_st f2, 16(_d), 0, 0;
        psq_st f3, 24(_d), 0, 0;
        psq_st f4, 32(_d), 1, 0;
    }
}

// ---- 80190520 ----
extern "C" MTH_tt_Matrix33* fn_80190520(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, unsigned short idx) {
    char* evp = (char*)ev;
    if (fn_80088C34(tr, ev) & 0x10) return 0;
    if ((long)idx == (long)tr->count8 - 2) {
        unsigned long u = tr->u18;
        if (u & 0x02000000) return (MTH_tt_Matrix33*)tr->data4;
        if (u & 0x04000000) return (MTH_tt_Matrix33*)tr->data4;
        if (u & 0x08000000) return (MTH_tt_Matrix33*)tr->data4;
        if (u & 0x20000) return (MTH_tt_Matrix33*)tr->data4;
        return (MTH_tt_Matrix33*)(tr->items + 8);
    }
    unsigned long u = tr->u18;
    if (u & 0x20000) {
        unsigned short fl;
        if (u & 0x80000000) fl = tr->u1c;
        else fl = *(unsigned short*)(evp + 0xa);
        if (fl & 2) return 0;
        if (u & 0x02000000) return (MTH_tt_Matrix33*)(tr->data4 + idx * 6 + 6);
        if (u & 0x04000000) return (MTH_tt_Matrix33*)(tr->data4 + idx * 0xc + 0xc);
        if (u & 0x08000000) return (MTH_tt_Matrix33*)(tr->data4 + idx * 0x12 + 0x12);
        return (MTH_tt_Matrix33*)(tr->data4 + idx * 0x24 + 0x24);
    }
    if (*(unsigned short*)(evp + 0x2e) & 2) return 0;
    return (MTH_tt_Matrix33*)(evp + 0x34);
}

// ---- 801906BC ----
// paired-single load of the packed scale (qr6) into a 3-float temp
extern "C" void fn_801906BC(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, unsigned short idx, MTH_tt_Matrix33* out) {
    if (out == 0) return;
    unsigned long u = tr->u18;
    if (u & 0x02000000) {
        const void* src = fn_80190520(tr, ev, idx);
        if (src == 0) goto identity;
        float tmp[3];
        register const void* qsrc = src;
        register float* tp = tmp;
        register float q;
        asm {
            psq_l q, 0(qsrc), 0, 6;
            psq_st q, 0(tp), 0, 0;
            psq_l q, 4(qsrc), 1, 6;
            psq_st q, 8(tp), 1, 0;
        }
        fn_801904D0(out);
        out->m[0][0] = tmp[0] + 1.0f;
        out->m[1][1] = tmp[1] + 1.0f;
        out->m[2][2] = tmp[2] + 1.0f;
        return;
    }
    if (u & 0x04000000) {
        const float* src = (const float*)fn_80190520(tr, ev, idx);
        if (src == 0) goto identity;
        fn_801904D0(out);
        out->m[0][0] = src[0];
        out->m[1][1] = src[1];
        out->m[2][2] = src[2];
        return;
    }
    if (u & 0x08000000) {
        const void* src = fn_80190520(tr, ev, idx);
        if (src == 0) goto identity;
        fn_801904F4(out, src);
        out->m[0][0] += 1.0f;
        out->m[1][1] += 1.0f;
        out->m[2][2] += 1.0f;
        return;
    }
    if (fn_80190520(tr, ev, idx) != 0) return;
identity:
    fn_801904D0(out);
}

// ---- 8019080C ----
// NONMATCHING: 99% register allocation and scheduling of the short conversions; logic verified
// Script-track item writer (counterpart of fn_8018FA44): stores the item's values into the stream cursor.
extern "C" unsigned long* fn_8019080C(EVE_tt_LoadCtx* ctx, EVE_tt_Track* tr, unsigned short idx,
                                      unsigned long* cur, unsigned short* ps) {
    unsigned long* sp8 = cur;
    long first = 0;
    if ((ctx->flags8 & 8) != 0 && (long)idx == (long)tr->count8 - 1) first = 1;
    sp8 = fn_8018DCE8(ctx, tr, idx, cur, ps);
    if (first != 0 && ctx->ver14 >= 0xD) return sp8;
    if (tr->u18 & 0x20000) {
        MTH_tt_Matrix33* p31 = 0;
        short* p30 = 0;
        float* p29 = 0;
        short* p28 = 0;
        char* item = (char*)fn_80196688(tr, idx);
        unsigned long u = tr->u18;
        if (u & 0x02000000) {
            p30 = (short*)(tr->data4 + idx * 6);
        } else if (u & 0x04000000) {
            p29 = (float*)(tr->data4 + idx * 0xc);
        } else {
            if (u & 0x08000000) p28 = (short*)(tr->data4 + idx * 0x12);
            if (!(u & 0x08000000)) p31 = (MTH_tt_Matrix33*)(tr->data4 + idx * 0x24);
        }
        unsigned short fl = fn_80088C34(tr, (EVE_tt_BaseEvent*)item);
        if (fl & 0x800) {
            if (tr->u18 & 0x02000000) {
                p30[0] = 0;
                p30[1] = 0;
                p30[2] = 0;
            } else if (tr->u18 & 0x04000000) {
                fn_80017540(p29, 1.0f, 1.0f, 1.0f);
            } else if (tr->u18 & 0x08000000) {
                p28[0] = 0; p28[1] = 0; p28[2] = 0; p28[3] = 0; p28[4] = 0; p28[5] = 0; p28[6] = 0; p28[7] = 0; p28[8] = 0;
            } else {
                fn_801904D0(p31);
            }
        } else if (fl & 0x2000) {
            float v0 = fn_8002CE54(&sp8, 2, 0);
            float v1 = fn_8002CE54(&sp8, 2, 0);
            float v2 = fn_8002CE54(&sp8, 2, 0);
            if (tr->u18 & 0x02000000) {
                short c0 = (short)(lbl_8054F098 * (v0 - 1.0f) + lbl_8054F0DC);
                short c1 = (short)(lbl_8054F098 * (v1 - 1.0f) + lbl_8054F0DC);
                short c2 = (short)(lbl_8054F098 * (v2 - 1.0f) + lbl_8054F0DC);
                p30[0] = c0;
                p30[1] = c1;
                p30[2] = c2;
            } else if (tr->u18 & 0x04000000) {
                fn_80017540(p29, v0, v1, v2);
            } else if (tr->u18 & 0x08000000) {
                short c0 = (short)(lbl_8054F098 * (v0 - 1.0f) + lbl_8054F0DC);
                short c1 = (short)(lbl_8054F098 * (v1 - 1.0f) + lbl_8054F0DC);
                short c2 = (short)(lbl_8054F098 * (v2 - 1.0f) + lbl_8054F0DC);
                p28[0] = c0;
                p28[1] = 0; p28[2] = 0; p28[3] = 0;
                p28[4] = c1;
                p28[5] = 0; p28[6] = 0; p28[7] = 0;
                p28[8] = c2;
            } else {
                fn_801904D0(p31);
                p31->m[0][0] = v0;
                p31->m[1][1] = v1;
                p31->m[2][2] = v2;
            }
        } else {
            if (tr->u18 & 0x02000000) {
                p30[0] = Priv_Readi16((void**)&sp8, 2, 0);
                p30[1] = Priv_Readi16((void**)&sp8, 2, 0);
                p30[2] = Priv_Readi16((void**)&sp8, 2, 0);
            } else if (tr->u18 & 0x04000000) {
                p29[0] = fn_8002CE54(&sp8, 2, 0);
                p29[1] = fn_8002CE54(&sp8, 2, 0);
                p29[2] = fn_8002CE54(&sp8, 2, 0);
            } else if (tr->u18 & 0x08000000) {
                fn_8002D8E4(p28, &sp8, 9, 2, 0);
            } else {
                fn_8002D55C(p31, &sp8, 2, 0);
            }
        }
    } else {
        char* item = (char*)fn_80196688(tr, idx);
        if (ctx->ver14 <= 6) {
            fn_801904D0((MTH_tt_Matrix33*)(item + 8));
            float* m = (float*)(item + 8);
            m[0] = lbl_804BEB78[0];
            m[4] = lbl_804BEB78[1];
            m[8] = lbl_804BEB78[2];
        } else {
            unsigned short u2 = *(unsigned short*)(item + 2);
            if (u2 & 0x800) {
                fn_801904D0((MTH_tt_Matrix33*)(item + 8));
            } else if (u2 & 0x2000) {
                fn_801904D0((MTH_tt_Matrix33*)(item + 8));
                float* m = (float*)(item + 8);
                m[0] = fn_8002CE54(&sp8, 2, 0);
                m[4] = fn_8002CE54(&sp8, 2, 0);
                m[8] = fn_8002CE54(&sp8, 2, 0);
            } else {
                fn_8002D55C(item + 8, &sp8, 2, 0);
            }
        }
    }
    return sp8;
}

// ---- 80190D40 ----
void EVE::ScriptEvent_Destroy(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_SItem* it = (EVE_tt_SItem*)(tr->items + idx * 8);
    if (it->p4 != 0) fn_800403C4(lbl_804A807C, it->p4);
    it->p4 = 0;
}

// ---- 80190D94 ----
// Script item load: resolves the item's header, reads the opcode count and copies the opcodes into a
// heap block (word 0 = count, then count - 1 words) owned by the current thread's heap owner.
extern "C" unsigned long* fn_80190D94(void* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* cur,
                                      unsigned short* ps) {
    unsigned long* sp8 = cur;
    sp8 = fn_8018A2FC(tr, idx, cur, ps);
    EVE_tt_SItem* it = (EVE_tt_SItem*)(tr->items + (unsigned long)idx * 8);
    unsigned long count = fn_8002CCDC(&sp8, 2, 0, 0);
    it->p4 = 0;
    if (count != 0) {
        // owner id of the current thread (OSGetThreadSpecific(0) table, index at heap+0x388), 0 without one
        unsigned long* t = (unsigned long*)fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long k = (t != 0) ? t[*(unsigned long*)(heap + 0x388)] : 0;
        it->p4 = (unsigned long*)fn_800400DC(heap, count * 4, *(void**)(heap + k * 0x2C + 0x3C));
        it->p4[0] = count;
        fn_8002D9B8(it->p4 + 1, &sp8, count - 1, 2, 0);
    }
    return sp8;
}

// ---- 80190E7C ----
// NONMATCHING: 99% loop register allocation; logic verified
void EVE::ScriptTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr) {
    EVE_tt_SItem* it = (EVE_tt_SItem*)tr->items;
    for (unsigned short i = 0; i < tr->count8; i++, it++) {
        if (it->p4 != 0) SCR::ResolveNodes((unsigned long*)((char*)it->p4 + 4), 0, 0);
    }
}

// ---- 80190EE4 ----
// NONMATCHING: 98% register allocation of the script-VM save/restore loads; logic verified
// Script event: saves the script-VM frame (depth at +0, frames of 0x238 bytes at +4, state at +0x23804..+0x23814),
// runs the event's opcode chain through the table lbl_804B2904 (record: +4 = function, +8 = tag), then restores it.
extern char* lbl_8054DDF0;
extern char lbl_804B2904[0x10];       // table: +0 base, +4 record stride, +0xC record count
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
typedef unsigned long* (*EVE_tt_OpFn)(unsigned long* v);

void EVE::ScriptEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p) {
    unsigned long* block = *(unsigned long**)((char*)ev + 4);
    if (block == 0) return;
    unsigned long* var24 = 0;
    char sp8[0x238 * 5];
    unsigned long depth = *(unsigned long*)lbl_8054DDF0;
    unsigned long r31 = *(unsigned long*)(lbl_8054DDF0 + 0x23814);
    unsigned long r30 = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    unsigned long r29 = *(unsigned long*)(lbl_8054DDF0 + 0x23810);
    unsigned long r28 = *(unsigned long*)(lbl_8054DDF0 + 0x23804);
    unsigned long r27 = *(unsigned long*)(lbl_8054DDF0 + 0x23808);
    if (depth + 1 < 5) {
        memcpy(sp8, lbl_8054DDF0 + 4, (depth + 1) * 0x238);
    } else {
        var24 = (unsigned long*)fn_80040290(lbl_804A807C, (depth + 1) * 0x238);
        memcpy(var24, lbl_8054DDF0 + 4, (*(unsigned long*)lbl_8054DDF0 + 1) * 0x238);
    }
    *(unsigned long*)(lbl_8054DDF0 + 0x23810) = 0;
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = 0;
    *(unsigned long*)(lbl_8054DDF0 + 0x23814) = 0;
    *(unsigned long*)lbl_8054DDF0 = 0;
    unsigned long pv8 = *(unsigned long*)((char*)p + 8);
    *(unsigned long*)(lbl_8054DDF0 + 0x23808) = pv8;
    *(unsigned long*)(lbl_8054DDF0 + 0x23804) = pv8;
    memset(lbl_8054DDF0 + 4, 0, 0x238);
    unsigned long* v3 = block + 1;
    unsigned long n = (*(unsigned long**)((char*)ev + 4))[0];   // reloaded after the memset call
    unsigned long flag = 0;
    if (n > 3) {
        unsigned long a = v3[2];
        unsigned long count = *(unsigned long*)(lbl_804B2904 + 0xc);
        if (a < count) {
            unsigned long stride = *(unsigned long*)(lbl_804B2904 + 4);
            char* base = *(char**)lbl_804B2904;
            if (*(unsigned long*)(base + a * stride + 8) == 0x080C0000) {
                if (n > 6) {
                    unsigned long b = v3[5];
                    if (b < count && *(unsigned long*)(base + b * stride + 8) == 0x080D0000 && v3[4] == 0) {
                        v3 += 6;
                        flag = 1;
                        *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)p + 0xc);
                    }
                }
                if (v3[1] == 0 && flag == 0) v3 += 3;
            }
        }
    }
    while ((unsigned long)v3 > 6 && *v3 != 0) {
        unsigned long idx = *v3;
        char* rec = *(char**)lbl_804B2904 + idx * *(unsigned long*)(lbl_804B2904 + 4);
        v3 = ((EVE_tt_OpFn)(*(void**)(rec + 4)))(v3);
    }
    *(unsigned long*)(lbl_8054DDF0 + 0x23814) = r31;
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = r30;
    *(unsigned long*)(lbl_8054DDF0 + 0x23810) = r29;
    *(unsigned long*)(lbl_8054DDF0 + 0x23804) = r28;
    *(unsigned long*)(lbl_8054DDF0 + 0x23808) = r27;
    *(unsigned long*)lbl_8054DDF0 = depth;
    unsigned long d2 = *(unsigned long*)lbl_8054DDF0 + 1;
    if (d2 < 5) {
        memcpy(lbl_8054DDF0 + 4, sp8, d2 * 0x238);
        return;
    }
    memcpy(lbl_8054DDF0 + 4, var24, d2 * 0x238);
    fn_80040488(lbl_804A807C, var24);
}
