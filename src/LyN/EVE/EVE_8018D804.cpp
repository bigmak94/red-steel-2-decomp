// CAMOrder_Shake load/duplicate/init, EVE interpolation and morphing event helpers, packet D0431, 0x8018D804-0x8018EC5C (part of a larger TU).
#include "LyN/lyn.h"

struct MTH_tt_Curve;
struct OBJ {
    void HieSetFather(OBJ* father);
    void* pt_GetMatrixInit();
};
struct MTH_tt_TrMatrix { char pad[0x90]; };
enum GOM_Type { GOM_TYPE_3 = 3 };
struct K3D_geometric {
    void* po_GetGOM(GOM_Type type, unsigned long u);
};

extern char lbl_804A807C[0x480];       // K3D heap
extern void* lbl_8054DD84;             // universe
extern "C" char __vt__8CAMOrder[];
extern "C" char __vt__14CAMOrder_Shake[];

extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, long c, unsigned long n);
extern "C" void* fn_802CC540(long which);

// Stream reader: the cursor is passed by address and advanced by each read.
extern "C" unsigned long fn_8002CCDC(unsigned long** s, unsigned long n, unsigned long a, unsigned long b);
extern "C" void fn_8002CE84(void* dst, unsigned long** s, unsigned long n, unsigned long b);
extern "C" float fn_8002CE54(unsigned long** s, unsigned long n, unsigned long a);
extern "C" void fn_8002D720(void* dst, unsigned long** s, unsigned long n, unsigned long type, unsigned long flags);
extern "C" void fn_8002D9B8(void* dst, unsigned long** s, unsigned long n, unsigned long type, unsigned long flags);
extern "C" void fn_8002DA90(void* dst, unsigned long** s, unsigned long n, unsigned long type, unsigned long flags);
extern "C" unsigned long* fn_8018A2FC(void* tr, unsigned short idx, unsigned long* cur, unsigned short* ps);

extern "C" unsigned long fn_80088C34(void* track, void* ev);
extern "C" void* fn_80196688(void* track, unsigned short idx);
extern "C" OBJ* fn_800858BC(OBJ* o);
extern "C" OBJ* fn_800858D8(OBJ* o);
extern "C" long fn_800B5E30(void* a, void* b, void* c, unsigned long flags);
extern "C" void* fn_80076DE4(void* universe, char* name, long kind, long flags);
extern "C" void* fn_800852EC(void* o, unsigned long u);

struct MTH_tt_Curve;
void MTH_CurveDestroy(MTH_tt_Curve* c);
MTH_tt_Curve* MTH_CurveLoadBuffer(unsigned long** s);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);

// ---- CAMOrder_Shake (object size 0x78) ----
struct CAMOrder_Shake {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    unsigned long f04;          // +0x04 (base data, 0x44 bytes from +4)
    float f08[2];               // +0x08
    float f10;                  // +0x10
    float f14;                  // +0x14
    float f18;                  // +0x18
    float f1c;                  // +0x1C
    float f20;                  // +0x20
    float f24;                  // +0x24
    float f28;                  // +0x28
    float f2c;                  // +0x2C
    float f30;                  // +0x30
    char pad34[0x10];
    unsigned long f44;          // +0x44
    unsigned long f48;          // +0x48 Shake data, 0x30 bytes from +0x48
    char pad4c[0x2c];

    CAMOrder_Shake* po_Duplicate() const;
    unsigned long* Load(unsigned long* p);
    void InitializeParameters();
    void InitializeVariables();
    ~CAMOrder_Shake();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// Stream-cursor based loader: reads the base block then the Shake block, returns the new cursor.
unsigned long* CAMOrder_Shake::Load(unsigned long* p) {
    unsigned long* cur = p;
    fn_8002CCDC(&cur, 2, 0, 0);
    f04 = fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CE84(&f08, &cur, 2, 0);
    f14 = fn_8002CE54(&cur, 2, 0);
    f18 = fn_8002CE54(&cur, 2, 0);
    f1c = fn_8002CE54(&cur, 2, 0);
    f20 = fn_8002CE54(&cur, 2, 0);
    f24 = fn_8002CE54(&cur, 2, 0);
    f28 = fn_8002CE54(&cur, 2, 0);
    f2c = fn_8002CE54(&cur, 2, 0);
    f30 = fn_8002CE54(&cur, 2, 0);
    f44 = fn_8002CCDC(&cur, 2, 0, 0);
    vf7();
    return cur;
}

CAMOrder_Shake* CAMOrder_Shake::po_Duplicate() const {
    unsigned long* t = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long k = (t != 0) ? t[*(unsigned long*)(heap + 0x388)] : 0;
    void* m = fn_800400DC(heap, 0x78, *(void**)(heap + k * 0x2c + 0x3c));
    CAMOrder_Shake* p = (CAMOrder_Shake*)m;
    if (p) {
        *(void**)m = __vt__8CAMOrder;
        *(void**)m = __vt__14CAMOrder_Shake;
    }
    memcpy(&p->f04, &f04, 0x44);
    memcpy(&p->f48, &f48, 0x30);
    return p;
}

void CAMOrder_Shake::InitializeParameters() {
    register CAMOrder_Shake* self = this;
    register float zero = 0.0f;
    register float pair;
    f04 = 15;
    asm {
        ps_merge00 pair, zero, zero
        psq_st pair, 8(self), 0, 0
    }
    f10 = -1.0f;
    f14 = 3.0f;
    f18 = 2.0f;
    f1c = 2.0f;
    f20 = 2.0f;
    f24 = 0.25f;
    f28 = 2.5f;
    f2c = 3.0f;
    f30 = 2.5f;
    f44 = 20;
}

void CAMOrder_Shake::InitializeVariables() {
    memset(&f48, 0, 0x30);
    f48 = 1;
}

extern "C" void fn_8018DA8C() {
}

CAMOrder_Shake::~CAMOrder_Shake() {
}

extern "C" void fn_8018DAE0() {
}

// ---- EVE ----
struct EVE_tt_ModSub {
    char pad00[0xb8];
    void* obj;                   // +0xB8 (modifier +0xD8)
    void* GetObj() { return obj; }
};
struct EVE_tt_Modifier {
    char pad00[0x0a];
    unsigned short typeA;        // +0x0A
    char pad0c[0x20 - 0x0c];
    EVE_tt_ModSub sub;           // +0x20 sub-object
};
struct EVE_tt_Param {
    float f00;
    char pad04[8];
    EVE_tt_Modifier* c0c;        // +0x0C
    char pad10[8];
    float f18;                   // +0x18, stride 0x1C
};
struct EVE_tt_Track {            // stride 0x20
    char* items;                 // +0x00 event array
    char pad04[4];
    unsigned short count8;       // +0x08
    unsigned short flagsA;       // +0x0A
    unsigned char kindC;         // +0x0C
    unsigned char pad0d;
    unsigned char chanE;         // +0x0E
    char pad0f[0x14 - 0x0f];
    unsigned long u14;           // +0x14
    unsigned long u18;           // +0x18 bit 31 = skip on load
    char pad1c[4];
};
struct EVE_tt_ListTracks {
    EVE_tt_Track* tracks;        // +0x00
    unsigned long count;         // +0x04
};
struct EVE_tt_ListParams {
    char pad00[8];
    OBJ* obj8;                   // +0x08
    EVE_tt_Param* params;        // +0x0C
};
// Interpolated event (flags16 at +2, pointer at +4). Extended events point at a side block.
struct EVE_tt_INTevent {
    unsigned short kind0;
    unsigned short flags2;
    void* p4;
    char pad08[0x10];
};
// Side block of an extended interpolated event.
struct EVE_tt_INText {
    unsigned long u0;            // +0x00 flags (bit 0/1 = control point sets, bit 0 cleared when both)
    unsigned long u4;            // +0x04 (0xFF = no object)
    void* p8;                    // +0x08 heap block
    char pad0c[0x0c];
    void* p18;                   // +0x18 control points
    void* curve1c;               // +0x1C
};
struct EVE_tt_CtrlPts;
struct EVE_tt_ObjBase {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void* f3();
};

struct EVE {
    static void DestroyControlPoints(EVE_tt_CtrlPts* c);
    static EVE_tt_CtrlPts* pt_LoadControlPoints(unsigned long** s);
    static unsigned long u32_GetNumTimeKeys(const EVE_tt_CtrlPts* c);
    static unsigned long* CommentEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                                 unsigned long* cur, unsigned short* ps);
    static void InterpEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void InterpEvent_DestroyExtended(EVE_tt_Track* tr, EVE_tt_INTevent* ev);
    static void InterpEvent_SetCurve(EVE_tt_INTevent* ev, MTH_tt_Curve* curve);
    static MTH_tt_Curve* InterpEvent_pt_GetCurve(EVE_tt_INTevent* ev);
    static void InterpEvent_f32_EvaluateTime(EVE_tt_INTevent* ev, EVE_tt_Param* p);
    static long InterpEvent_b_ComputeIK(OBJ* obj, unsigned long a, unsigned long b);
    static unsigned long u32_GetTrackByChannel(EVE_tt_ListTracks* lt, unsigned short a, unsigned short b);
    static void GetTrackByChannel(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned short a,
                                  unsigned short b, EVE_tt_Track*& tr, EVE_tt_Param*& p);
    static void MorphingEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static unsigned long* MorphingEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                                  unsigned long* cur, unsigned short* ps);
    static void* MorphingEvent_po_GetModifier(EVE_tt_Param* p, EVE_tt_Track* tr);
};

// ---- 8018DAE4 ----
unsigned long* EVE::CommentEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                           unsigned long* cur, unsigned short* ps) {
    cur = fn_8018A2FC(tr, idx, cur, ps);
    char* ev = tr->items + idx * 0x8c;
    fn_8002D720(ev + 4, &cur, 0x80, 2, 0);
    *(unsigned long*)(ev + 0x84) = fn_8002CCDC(&cur, 2, 0, 0);
    *(unsigned long*)(ev + 0x88) = fn_8002CCDC(&cur, 2, 0, 0);
    return cur;
}

// ---- 8018DB88 ----
void EVE::InterpEvent_Destroy(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_INTevent* ev = (EVE_tt_INTevent*)fn_80196688(tr, idx);
    unsigned long flags = fn_80088C34(tr, ev);
    if (((unsigned short)flags) & 0x80a0) {
        InterpEvent_DestroyExtended(tr, ev);
    }
    if (((unsigned short)flags) & 0x100) {
        MTH_CurveDestroy((MTH_tt_Curve*)ev->p4);
        ev->p4 = 0;
    }
}

// ---- 8018DC08 ----
void EVE::InterpEvent_DestroyExtended(EVE_tt_Track* tr, EVE_tt_INTevent* ev) {
    unsigned long flags = fn_80088C34(tr, ev);
    if (((unsigned short)flags) & 0x80a0) {
        void* curve = ((EVE_tt_INText*)ev->p4)->curve1c;
        if (ev->flags2 & 0x80) {
            if (tr->kindC == 4) {
                fn_800403C4(lbl_804A807C, ((EVE_tt_INText*)ev->p4)->p8);
            }
        }
        if (ev->flags2 & 0x20) {
            DestroyControlPoints((EVE_tt_CtrlPts*)((EVE_tt_INText*)ev->p4)->p18);
            fn_800403C4(lbl_804A807C, ((EVE_tt_INText*)ev->p4)->p18);
        }
        fn_800403C4(lbl_804A807C, ev->p4);
        unsigned long nf = ev->flags2;
        nf &= 0xffff7f5f;
        ev->p4 = 0;
        ev->flags2 = (unsigned short)nf;
        InterpEvent_SetCurve(ev, (MTH_tt_Curve*)curve);
    }
}

// ---- 8018DCE8 ----
struct EVE_tt_LoadCtx {
    char pad00[8];
    unsigned long flags8;        // +0x08 bit 3 = first-key handling
    char pad0c[8];
    unsigned long ver14;         // +0x14 format version
};
struct EVE_tt_CtrlLoad {         // control-point block (0x0C bytes)
    unsigned long n;             // +0x00
    char* items;                 // +0x04 12-byte entries
    float* keys8;                // +0x08 two time keys
};
extern float lbl_804BEB78[4];
extern "C" long fn_8002CC1C(unsigned long** s, unsigned long n, unsigned long a);
extern "C" void fn_8003A4CC(void* dst, short* v);
extern "C" void fn_8002D0AC(void* dst, unsigned long** s, unsigned long n, unsigned long b);
extern "C" void fn_8002D55C(void* dst, unsigned long** s, unsigned long n, unsigned long b);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);

// Interpolated-event sub-block accessors: the target re-reads ev->p4 (and ->p18) after every call.
#define EVE_EXT(ev) ((EVE_tt_INText*)(ev)->p4)
#define EVE_CTRL(ev) ((EVE_tt_CtrlLoad*)EVE_EXT(ev)->p18)
// Four floats as two paired-single pairs (psq_l/psq_st f0, 0 and 8), the target's copy of the stack temporaries.
#define EVE_M_Copy16(d, s) { register const float* _s = (const float*)(s); register float* _d = (float*)(d); register float _t; asm { psq_l _t, 0(_s), 0, 0 ; psq_st _t, 0(_d), 0, 0 ; psq_l _t, 8(_s), 0, 0 ; psq_st _t, 8(_d), 0, 0 } }
// Vector copy (x/y pair + z) through an allocated register (MTH_M_VecCopy names f0, which reserves it for the whole function).
#define EVE_M_VecCopy(d, s) { register const float* _s = (const float*)(s); register float* _d = (float*)(d); register float _t; asm { psq_l _t, 0(_s), 0, 0 ; psq_st _t, 0(_d), 0, 0 ; psq_l _t, 8(_s), 1, 0 ; psq_st _t, 8(_d), 1, 0 } }
// (1,1,1) into a vector: z by a float store, x/y as one paired-single store.
#define EVE_M_SetOne3(v) { register float* _v = (float*)(v); register float _o = 1.0f; register float _p; _v[2] = _o; asm { ps_merge00 _p, _o, _o ; psq_st _p, 0(_v), 0, 0 } }
// 3x3 identity as paired singles (1 0 / 0 0 / 1 0 / 0 0 / 1).
#define EVE_M_Mat33Identity(m) { register float* _m = (float*)(m); register float _z; register float _o; _o = 1.0f; _z = 0.0f; asm { ps_merge01 _o, _o, _z ; psq_st _o, 0(_m), 0, 0 ; psq_st _z, 8(_m), 0, 0 ; psq_st _o, 16(_m), 0, 0 ; psq_st _z, 24(_m), 0, 0 ; psq_st _o, 32(_m), 1, 0 } }
inline EVE_tt_INTevent* EVE_GetINTevent(EVE_tt_Track* tr, unsigned short idx) {
    return (EVE_tt_INTevent*)fn_80196688(tr, idx);
}
// Loads one interpolated event of a track: base event, legacy (ver <= 6) rotation/scale prefix into lbl_804BEB78,
// the extended side block (flags 0x80a0; control points 0x20, per-kind value 0x80, object index 0x8000) and the curve (0x100).
extern "C" unsigned long* fn_8018DCE8(EVE_tt_LoadCtx* ctx, EVE_tt_Track* tr, unsigned long idx, unsigned long* cur,
                                      unsigned short* ps) {
    unsigned long isFirst = 0;
    if (ctx->flags8 & 8) {
        if ((int)(unsigned short)idx == (int)tr->count8 - 1) {
            isFirst = 1;
        }
    }
    cur = fn_8018A2FC(tr, (unsigned short)idx, cur, ps);
    if (tr->u18 & 0x80000000UL) {
        return cur;
    }
    EVE_tt_INTevent* ev = EVE_GetINTevent(tr, (unsigned short)idx);
    if (isFirst && ctx->ver14 >= 0xd) {
        ev->flags2 = 2;
        return cur;
    }
    if (ctx->ver14 <= 6) {
        unsigned long f = ev->flags2;
        if (f & 0x400) {
            short sh[3];
            sh[0] = (short)fn_8002CC1C(&cur, 2, 0);
            sh[1] = (short)fn_8002CC1C(&cur, 2, 0);
            sh[2] = (short)fn_8002CC1C(&cur, 2, 0);
            fn_8003A4CC(lbl_804BEB78, sh);
        } else if (f & 0x2000) {
            EVE_M_SetOne3(lbl_804BEB78);
            lbl_804BEB78[3] = 0.0f;
        } else {
            fn_8002CE84(lbl_804BEB78, &cur, 2, 0);
            if (ev->flags2 & 0x800) {
                lbl_804BEB78[3] = 0.0f;
            } else {
                lbl_804BEB78[3] = fn_8002CE54(&cur, 2, 0);
            }
        }
    }
    ev->p4 = 0;
    if ((ev->flags2 & 0x80a0) || (ctx->ver14 <= 6 && (ev->flags2 & 0x4200))) {
        ev->p4 = fn_8001CBD8(lbl_804A807C, 0x20);
        memset(ev->p4, 0, 0x20);
        if (ctx->ver14 >= 5) {
            EVE_EXT(ev)->u0 = fn_8002CCDC(&cur, 2, 0, 0);
        }
        if (ev->flags2 & 0x20) {
            if (ctx->ver14 >= 9) {
                EVE_EXT(ev)->p18 = EVE::pt_LoadControlPoints(&cur);
            } else {
                EVE_EXT(ev)->p18 = fn_8001CBD8(lbl_804A807C, 0xc);
                if (ctx->ver14 >= 5) {
                    EVE_CTRL(ev)->n = fn_8002CCDC(&cur, 2, 0, 0);
                } else {
                    EVE_EXT(ev)->u0 = 0;
                    if (ev->flags2 & 0x60) {
                        unsigned long cnt = 0;
                        if (ev->flags2 & 0x20) {
                            EVE_EXT(ev)->u0 |= 1;
                            cnt = 1;
                        }
                        if (ev->flags2 & 0x40) {
                            EVE_EXT(ev)->u0 |= 2;
                            cnt++;
                        }
                        unsigned long nf = ev->flags2;
                        nf &= 0xffffff9f;
                        ev->flags2 = (unsigned short)nf;
                        ev->flags2 |= 0x20;
                        EVE_CTRL(ev)->n = cnt;
                    }
                }
                EVE_CTRL(ev)->items = (char*)fn_8001CBD8(lbl_804A807C, EVE_CTRL(ev)->n * 0xc);
                unsigned long off;
                unsigned long k;
                k = 0;
                off = 0;
                for (; k < EVE_CTRL(ev)->n; k++, off += 0xc) {
                    fn_8002CE84(EVE_CTRL(ev)->items + off, &cur, 2, 0);
                }
                EVE_CTRL(ev)->keys8 = 0;
                if (EVE::u32_GetNumTimeKeys((EVE_tt_CtrlPts*)EVE_CTRL(ev))) {
                    EVE_CTRL(ev)->keys8 = (float*)fn_8001CBD8(lbl_804A807C, 8);
                    EVE_CTRL(ev)->keys8[0] = 0.33333334f;
                    EVE_CTRL(ev)->keys8[1] = 0.6666667f;
                }
                if ((EVE_EXT(ev)->u0 & 3) == 3) {
                    EVE_EXT(ev)->u0 = EVE_EXT(ev)->u0 & ~1UL;
                }
            }
        }
        if (ev->flags2 & 0x80) {
            if (ctx->ver14 >= 8) {
                switch (tr->kindC) {
                case 2:
                    fn_8002CE84((char*)EVE_EXT(ev) + 8, &cur, 2, 0);
                    break;
                case 3:
                    fn_8002D0AC((char*)EVE_EXT(ev) + 8, &cur, 2, 0);
                    break;
                case 4:
                    EVE_EXT(ev)->p8 = fn_800400DC(lbl_804A807C, 0x24, (void*)1);
                    fn_8002D55C(EVE_EXT(ev)->p8, &cur, 2, 0);
                    break;
                }
            } else {
                float t[4];
                t[0] = fn_8002CE54(&cur, 2, 0);
                t[1] = fn_8002CE54(&cur, 2, 0);
                t[2] = fn_8002CE54(&cur, 2, 0);
                t[3] = fn_8002CE54(&cur, 2, 0);
                switch (tr->kindC) {
                case 2:
                    EVE_M_VecCopy((char*)EVE_EXT(ev) + 8, t);
                    break;
                case 3:
                    EVE_M_Copy16((char*)EVE_EXT(ev) + 8, t);
                    break;
                case 4:
                    // old format: a scale matrix (3x3 identity, then the diagonal from t[0..2])
                    EVE_EXT(ev)->p8 = fn_800400DC(lbl_804A807C, 0x24, (void*)1);
                    EVE_M_Mat33Identity(EVE_EXT(ev)->p8);
                    ((float*)EVE_EXT(ev)->p8)[0] = t[0];
                    ((float*)EVE_EXT(ev)->p8)[4] = t[1];
                    ((float*)EVE_EXT(ev)->p8)[8] = t[2];
                    break;
                }
            }
        }
        if (ev->flags2 & 0x8000) {
            EVE_EXT(ev)->u4 = fn_8002CCDC(&cur, 2, 0, 0);
        }
        // old formats: a block allocated only for the 0x4200 flags (no 0x80a0 data) is released again
        if (ctx->ver14 <= 6 && (ev->flags2 & 0xc2a0) == 0x4200) {
            fn_800403C4(lbl_804A807C, ev->p4);
            ev->p4 = 0;
        }
    }
    if (ev->flags2 & 0x100) {
        MTH_tt_Curve* curve = MTH_CurveLoadBuffer(&cur);
        EVE::InterpEvent_SetCurve(ev, curve);
    }
    return cur;
}

// ---- 8018E354 ----
extern "C" void fn_80192E28(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Vector3* out);
extern "C" float fn_80196B88(EVE_tt_ListTracks* lt, unsigned long idx);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
// Dolphin SDK PSVECSubtract (paired singles with fixed f0-f3): d = a - b.
#define EVE_PSVEC_SUB(a, b, d) { register const float* _pa = (const float*)(a); register const float* _pb = (const float*)(b); register float* _pd = (float*)(d); asm { psq_l f0, 0(_pa), 0, 0 ; psq_l f1, 0(_pb), 0, 0 ; psq_l f2, 8(_pa), 1, 0 ; ps_sub f1, f0, f1 ; psq_l f3, 8(_pb), 1, 0 ; ps_sub f0, f2, f3 ; psq_st f1, 0(_pd), 0, 0 ; psq_st f0, 8(_pd), 1, 0 } }
// Vector copy through f2/f0 (x/y pair, then z).
#define EVE_PSVEC_COPY(d, s) { register const float* _cs = (const float*)(s); register float* _cd = (float*)(d); asm { psq_l f2, 0(_cs), 0, 0 ; psq_l f0, 8(_cs), 1, 0 ; psq_st f2, 0(_cd), 0, 0 ; psq_st f0, 8(_cd), 1, 0 } }
// NONMATCHING: 98.9% only the GPR numbering differs (the target gives the three asm pointers r31-r29 and the end index r25)
extern "C" float fn_8018E354(EVE_tt_ListTracks* lt) {
    register const float* pa;
    register const float* pb;
    register float* pd;
    EVE_tt_Track* t;
    unsigned long skipped;
    unsigned short k;
    unsigned long last;
    float sum;
    skipped = 0;
    t = 0;
    for (unsigned long i = 0; i < lt->count; i++) {
        t = &lt->tracks[i];
        if (t->chanE == 0 && t->kindC == 2) {
            break;
        }
        skipped++;
    }
    if (skipped < lt->count) {
        if (t->count8 >= 2) {
            last = (unsigned short)(t->count8 - 1);
            sum = 0.0f;
            fn_80196688(t, 0);
            MTH_tt_Vector3 prev;
            fn_80192E28(t, 0, &prev);
            for (k = 1; k < last; k++) {
                fn_80196688(t, k);
                MTH_tt_Vector3 cur;
                fn_80192E28(t, k, &cur);
                MTH_tt_Vector3 d;
                pa = (const float*)&prev;
                pb = (const float*)&cur;
                pd = (float*)&d;
                EVE_PSVEC_SUB(pa, pb, pd);
                sum += PSVECMag(&d);
                EVE_PSVEC_COPY(pa, pb);
            }
            return sum / fn_80196B88(lt, skipped);
        }
    }
    return 0.0f;
}

// ---- 8018E4B8 ----
extern "C" OBJ* fn_8018E4B8(void* ctx, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_INTevent* ev) {
    unsigned short flags = fn_80088C34(tr, ev);
    if (flags & 0x8000) {
        if (((EVE_tt_INText*)ev->p4)->u4 == 0xff) {
            return *(OBJ**)ctx;
        }
        char* name = (char*)*(OBJ**)ctx + 0x2c;
        void* o = fn_80076DE4(lbl_8054DD84, name, 6, 0);
        return (OBJ*)fn_800852EC(o, (unsigned short)((EVE_tt_INText*)ev->p4)->u4);
    } else if (flags & 0x200) {
        OBJ* o = lp->obj8;
        if (o) {
            void* p = *(void**)((char*)o + 0x84);
            if (p) {
                return *(OBJ**)p;
            } else {
                return 0;
            }
        }
        return 0;
    } else {
        OBJ* o = lp->obj8;
        unsigned long ok = 0;
        if (o) {
            if (*(void**)((char*)o + 8)) ok = 1;
        }
        if (ok) {
            return fn_800858D8(o);
        }
        return 0;
    }
}

// ---- 8018E5B8 ----
extern "C" void fn_8018E5B8(void* ctx, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_INTevent* ev) {
    OBJ* obj = fn_8018E4B8(ctx, tr, lp, ev);
    if (obj) {
        if (obj != fn_800858BC(lp->obj8)) {
            fn_80088C34(tr, ev);
            lp->obj8->HieSetFather(obj);
        }
    }
}

// ---- 8018E620 ----
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_80085184(void* m);
extern "C" void* fn_8006D108(void* o, long a, long b);
extern "C" OBJ* fn_8018E620(void* ctx, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_INTevent* ev,
                            MTH_tt_TrMatrix* out) {
    OBJ* obj;
    unsigned long flags = fn_80088C34(tr, ev);
    if (((unsigned short)flags) & 0x8000) {
        void* o0 = fn_80076DE4(lbl_8054DD84, (char*)*(OBJ**)ctx + 0x2c, 6, 0);
        unsigned long u4 = ((EVE_tt_INText*)ev->p4)->u4;
        if (u4 == 0xff) {
            obj = *(OBJ**)ctx;
        } else {
            obj = (OBJ*)fn_800852EC(o0, (unsigned short)u4);
        }
        if (obj == 0) {
            obj = fn_800858D8(lp->obj8);
            fn_800068C0("[EVE]ERR5052: ChangeFather event is linked to a non-existant bone. \n");
        }
        void* m = fn_8006D108(obj, 1, 1);
        if (out != m) {
            memcpy(out, m, 0x90);
        }
        return obj;
    } else if (((unsigned short)flags) & 0x200) {
        void* m = fn_8006D108(*(OBJ**)ctx, 1, 1);
        if (out != m) {
            memcpy(out, m, 0x90);
        }
        return *(OBJ**)ctx;
    } else {
        if (tr->flagsA & 0x400) {
            void* m = lp->obj8->pt_GetMatrixInit();
            if (out != m) {
                memcpy(out, m, 0x90);
            }
            return lp->obj8;
        }
        if (tr->flagsA & 0x8000) {
            if (*(OBJ**)ctx == 0) {
                fn_80085184(out);
            } else {
                void* m = (*(OBJ**)ctx)->pt_GetMatrixInit();
                if (out != m) {
                    memcpy(out, m, 0x90);
                }
            }
            return *(OBJ**)ctx;
        }
        if (tr->flagsA & 0x800) {
            if (fn_800858BC(lp->obj8)) {
                void* m = fn_8006D108(fn_800858BC(lp->obj8), 1, 1);
                if (out != m) {
                    memcpy(out, m, 0x90);
                }
                return fn_800858BC(lp->obj8);
            }
        }
        fn_80085184(out);
        return 0;
    }
}

// ---- 8018E820 ----
MTH_tt_Curve* EVE::InterpEvent_pt_GetCurve(EVE_tt_INTevent* ev) {
    if (ev->flags2 & 0x80a0) {
        return (MTH_tt_Curve*)((EVE_tt_INText*)ev->p4)->curve1c;
    }
    return (MTH_tt_Curve*)ev->p4;
}

// ---- 8018E844 ----
void EVE::InterpEvent_SetCurve(EVE_tt_INTevent* ev, MTH_tt_Curve* curve) {
    if (ev->flags2 & 0x80a0) {
        ((EVE_tt_INText*)ev->p4)->curve1c = curve;
    } else {
        ev->p4 = curve;
    }
    if (curve) {
        ev->flags2 = ev->flags2 | 0x100;
    } else {
        unsigned long nf = ev->flags2;
        nf &= 0xfffffeff;
        ev->flags2 = (unsigned short)nf;
    }
}

// ---- 8018E890 ----
void EVE::InterpEvent_f32_EvaluateTime(EVE_tt_INTevent* ev, EVE_tt_Param* p) {
    float* c = (float*)InterpEvent_pt_GetCurve(ev);
    c[2] = 0.0f;
    c[0] = 0.0f;
    c[1] = p->f18;
    c[3] = 1.0f;
    MTH_f32_CurveInterpolate((MTH_tt_Curve*)c, p->f00);
}

// ---- 8018E8E0 ----
long EVE::InterpEvent_b_ComputeIK(OBJ* obj, unsigned long a, unsigned long b) {
    if (obj == 0) return 1;
    if (fn_800858D8(obj) == 0) return 1;
    if (fn_800858D8(fn_800858D8(obj)) == 0) return 1;
    *(unsigned long*)((char*)obj + 0x18) |= 8;
    OBJ* x = fn_800858D8(obj);
    void* y;
    if (!(*(unsigned long*)((char*)x + 0x18) & 8)) {
        y = fn_800858D8(x);
    } else {
        return 1;
    }
    unsigned long fl = (a != 0 ? 0x400000UL : 0UL);
    void* z = fn_800858D8(obj);
    return fn_800B5E30(y, z, obj, fl | 0xAA0000UL);
}

// ---- 8018E9AC ----
unsigned long EVE::u32_GetTrackByChannel(EVE_tt_ListTracks* lt, unsigned short a, unsigned short b) {
    for (unsigned long n = 0; n < lt->count; n++) {
        EVE_tt_Track* t = &lt->tracks[n];
        if (t->kindC == (unsigned char)b && t->chanE == a) {
            return n;
        }
    }
    return 0xffffffff;
}

// ---- 8018EA08 ----
void EVE::GetTrackByChannel(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned short a, unsigned short b,
                            EVE_tt_Track*& tr, EVE_tt_Param*& p) {
    tr = 0;
    p = 0;
    unsigned long idx = u32_GetTrackByChannel(lt, a, b);
    if (idx != 0xffffffff) {
        tr = &lt->tracks[idx];
        if (lp) {
            p = &lp->params[idx];
        }
    }
}

// ---- 8018EA88 ----
void EVE::MorphingEvent_Destroy(EVE_tt_Track* tr, unsigned short idx) {
    char* ev = tr->items + idx * 0x40;
    if (*(void**)(ev + 0x3c)) {
        MTH_CurveDestroy(*(MTH_tt_Curve**)(ev + 0x3c));
        *(void**)(ev + 0x3c) = 0;
    }
}

// ---- 8018EAD4 ----
unsigned long* EVE::MorphingEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                            unsigned long* cur, unsigned short* ps) {
    cur = fn_8018A2FC(tr, idx, cur, ps);
    char* ev = tr->items + idx * 0x40;
    fn_8002D9B8(ev + 4, &cur, 6, 2, 0);
    fn_8002DA90(ev + 0x1c, &cur, 6, 2, 0);
    *(float*)(ev + 0x34) = fn_8002CE54(&cur, 2, 0);
    *(float*)(ev + 0x38) = fn_8002CE54(&cur, 2, 0);
    *(void**)(ev + 0x3c) = 0;
    if (fn_8002CCDC(&cur, 2, 0, 0) == 1) {
        *(MTH_tt_Curve**)(ev + 0x3c) = MTH_CurveLoadBuffer(&cur);
    }
    return cur;
}

// ---- 8018EBB8 ----
// NONMATCHING: 97.4% only the sub-object address: the target keeps `addi r4,r3,0x20; lwz r3,0xb8(r4)`, ours folds it to `lwz r3,0xd8(r3)`; logic verified
void* EVE::MorphingEvent_po_GetModifier(EVE_tt_Param* p, EVE_tt_Track* tr) {
    if (p == 0 || tr == 0) return 0;
    EVE_tt_Modifier* c = p->c0c;
    if (c == 0 || c->typeA != 3) return 0;
    void* o = c->sub.obj;
    void* g;
    if (o) {
        g = ((EVE_tt_ObjBase*)o)->f3();
    } else {
        g = 0;
    }
    if (g == 0) return 0;
    return ((K3D_geometric*)g)->po_GetGOM(GOM_TYPE_3, tr->u14);
}
