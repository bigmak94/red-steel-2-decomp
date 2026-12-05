// SLib insert (sound-library effect inserts): fade/gain/filter insert objects, engine 0x801C083C-0x801C17EC (packet D0227).
// Common layout: +0x00 vptr, +0x04 u32 flags (bit0 active, bit1, bit2), +0x06 u16 type, +0x08 owner SLib_instance*.
// fadein: +0x0C MTH_tt_Curve* (curve), +0x10 float fade time. fadeout: same, the curve at +0x0C, the float at +0x10.
// filter: +0x0C u32 freq, +0x10 u32 Q, +0x14 MTH_tt_Curve*. gain: +0x0C u32 level.
// po_Duplicate builds a fresh object of the same type, then calls its virtual Copy (vtable +0x10) with (new, source).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                         // SLib heap (type table at +0x388, 0x2C records)
extern char lbl_8044F4A8[];                              // vtable fn_801C09FC
extern char lbl_8044F4D8[];                              // vtable SLib_insert_instance_filter
extern char lbl_8044F4EC[];                              // vtable fn_801C0ED4 / fn_801C0F38
extern char lbl_8044F508[];                              // vtable fn_801C17B0
extern char lbl_8044F51C[];                              // vtable SLib_insert_gain
extern void* lbl_8054DD80;                               // curve load context
extern float lbl_8054F060;                               // 0.0f
extern float lbl_8054F0DC;                               // float bias (0.5f)
extern float lbl_8054F258;                               // float scale

extern "C" unsigned long fn_801D3548(void* p, long kind);
extern "C" void* fn_802CC540(long kind);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* info);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_801BDF08(void* self);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" long fn_8002CD98(void* cursor, long kind, long flags);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" void fn_800312A4(unsigned long id, void* dst, void* cb, void* ctx, long flags);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* ref);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(void* curve, float t);
extern "C" unsigned long LPF_ConvertGainToFc__4SLibFl(long gain);
extern "C" void* __ct__18SLib_insert_fadeinFv(void* self);
extern "C" unsigned long fn_801CF12C(void* self);
extern "C" void fn_801CD898(void* self);

class SLib_instance {
public:
    enum te_InstanceState { IS_0, IS_1, IS_2, IS_3, IS_4 };
    void RqState(te_InstanceState s);
};

// instance objects (fade / filter): +0x00 vptr, +0x04 flags, +0x08 owner insert, +0x0C state, +0x10 value, +0x14 pos.
struct SLib_fade_inst_ {
    void* vptr;
    unsigned long flags;
    char* ins;
    long state;
    long value;
    float pos;
};

typedef void (*SLib_DupFn)(void* self, void* src);
typedef long (*FilterCb)(char* pv);

// vtable view of the insert objects: the third virtual (+0x10, after the 2 header words) is Copy(SLib_insert*).
class SLib_insert_dup_base {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void CopyFrom(void* src);
};

// SLib heap allocation: per-thread heap slot from the table at heap+0x388 (records of 0x2C, user info at +0x3C).
// (a macro: an inline with ?: is not inlined at -O4,s)
#define SLib_HeapAlloc(heap, size, t)     fn_800400DC(heap, size, *(void**)(heap + ((t) ? (t)[*(unsigned long*)(heap + 0x388)] : 0) * 0x2C + 0x3C))

extern void* lbl_8054E004;                               // sound object (callback table at +0xA34)
extern float lbl_8054F430;                               // minimum distance (1e-5f)
extern float lbl_8054F078;                               // 1.0f
extern "C" unsigned long GetOutputFromRouting__4SLibFUl(void* self, unsigned long id);
extern "C" void* GetNextActiveMicro__4SLibFRl(void* self, long* out);
extern "C" void* GetGroupInsert__4SLibFUll(void* self, unsigned long id, long kind);
extern "C" float* pt_GetMicroOrientation__4SLibFl(void* self, long idx);
extern "C" void CalcOffset__17SLib_set_instanceFP14MTH_tt_Vector3lUl(void* self, float* out, long idx, unsigned long flags);
extern "C" void SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(void* micro, float& f);
extern "C" float PSVECMag(const float* v);
template <class T> void SLib_Clamp(T& v, T lo, T hi);
template <> void SLib_Clamp<unsigned long>(unsigned long& v, unsigned long lo, unsigned long hi);
// paired-single vector add / sub (the compiler schedules the two blocks together)
#define SLIB_VEC_ADD(d, a, b) { register float* _d = (float*)(d); register const float* _a = (const float*)(a); register const float* _b = (const float*)(b);     register float b0, a0, b1, a1, s0, s1;     asm { psq_l a0, 0(_a), 0, 0; psq_l b0, 0(_b), 0, 0; ps_add s0, a0, b0; psq_st s0, 0(_d), 0, 0;           psq_l a1, 8(_a), 1, 0; psq_l b1, 8(_b), 1, 0; ps_add s1, a1, b1; psq_st s1, 8(_d), 1, 0 } }
#define SLIB_VEC_SUB(d, a, b) { register float* _d = (float*)(d); register const float* _a = (const float*)(a); register const float* _b = (const float*)(b);     register float a0, b0, s0, a1, b1, s1;     asm { psq_l a0, 0(_a), 0, 0; psq_l b0, 0(_b), 0, 0; ps_sub s0, a0, b0; psq_st s0, 0(_d), 0, 0;           psq_l a1, 8(_a), 1, 0; psq_l b1, 8(_b), 1, 0; ps_sub s1, a1, b1; psq_st s1, 8(_d), 1, 0 } }
extern "C" float ProcessFilter__27SLib_insert_instance_filterFP13SLib_instancelPf(char* self, char* inst, long idx, float* out);

// ---- 0x801C083C: SLib_insert_fadein::u_GetRAMSize(unsigned long) const
extern "C" unsigned long u_GetRAMSize__18SLib_insert_fadeinCFUl(char* self, unsigned long n) {
    unsigned long r = 0x14;
    if (n != 0) {
        void* curve = *(void**)(self + 0x0C);
        if (curve != 0) r = fn_801D3548(curve, 1) + 0x14;
    }
    return r;
}

// ---- 0x801C0880: SLib_insert_fadein::po_Duplicate()
extern "C" void* po_Duplicate__18SLib_insert_fadeinFv(char* self) {
    unsigned long* t = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    void* obj = SLib_HeapAlloc(heap, 0x14, t);
    if (obj != 0) {
        obj = __ct__18SLib_insert_fadeinFv(obj);
    }
    ((SLib_insert_dup_base*)obj)->CopyFrom(self);
    return obj;
}

// ---- 0x801C091C: SLib_insert_fadein::Copy(SLib_insert*)
extern "C" void Copy__18SLib_insert_fadeinFP11SLib_insert(char* self, char* src) {
    void* old = *(void**)(self + 0x0C);
    if (old != 0) {
        MTH_CurveDestroyFile__FP12MTH_tt_Curve(old);
    }
    void* curve = *(void**)(src + 0x0C);
    *(void**)(self + 0x0C) = curve;
    if (curve != 0) {
        LOA_AddRefToAddress__FPvl(curve, 1);
    }
    *(float*)(self + 0x10) = *(float*)(src + 0x10);
}

// ---- 0x801C0984: SLib_insert_fadeout::Load(unsigned char**, unsigned long)
extern "C" void Load__19SLib_insert_fadeoutFPPUcUl(char* self, unsigned char** pp, unsigned long n) {
    unsigned long id = fn_8002CCDC(pp, 2, 0, 0);
    fn_800312A4(id, self + 0x0C, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    if (n >= 1) {
        *(float*)(self + 0x10) = fn_8002CE54(pp, 2, 0);
    }
}

// ---- 0x801C09FC: SLib_insert_instance_fadeout ctor (vtable lbl_8044F4A8): state 0, level = curve(lim[0]), flags 1|2|4
extern "C" void* fn_801C09FC(char* self, char* src) {
    SLib_fade_inst_* o = (SLib_fade_inst_*)self;
    o->flags = 0;
    o->vptr = lbl_8044F4A8;
    o->ins = src;
    o->state = 0;
    o->pos = 0.0f;
    o->value = 0;
    void* curve = *(void**)(src + 0x0C);
    if (curve != 0) {
        float lim0 = *(float*)curve;
        o->pos = lim0;
        o->value = (long)(100.0f * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(*(void**)(src + 0x0C), lim0) + 0.5f);
    }
    o->flags = 1;
    o->flags |= 2;
    o->flags |= 4;
    return self;
}

// ---- 0x801C0A98: SLib_insert_instance_fadeout::Notify (probable). kind 0 = reset level, 2 = start fade-out (parent/children
// get RqState(3)), 1 = per-frame tick on the instance state ctx+0x14: in state 3 the curve position advances by
// frame time (SLib+0x9D0) * (lim[1]-lim[0]) / fade time; at the end state 2 and fn_801CD898 stops the instance.
// The level (0..100) is added to the instance accumulator ctx+0x78.
// insert fadeout: +0x0C MTH_tt_Curve* (lim[0] start, lim[1] end), +0x10 float fade time.
struct SLib_fade_ins_ {
    char pad[0x0C];
    float* curve;
    float time;
};
#define FADE_INS ((SLib_fade_ins_*)o->ins)
#define FADE_LEVEL(c, t) ((long)(100.0f * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(c, t) + 0.5f))
// parent instance (+0x230) or every child (+0x234, count fn_801CF12C) gets state 3 (stop request)
#define FADE_STOP_ALL(ctx)                                                                  if (*(SLib_instance**)(ctx + 0x230) != 0) {                                                 (*(SLib_instance**)(ctx + 0x230))->RqState(SLib_instance::IS_3);                    } else if (*(SLib_instance***)(ctx + 0x234) != 0) {                                         for (unsigned long i = 0; i < fn_801CF12C(ctx); i++) {                                      SLib_instance* e = (*(SLib_instance***)(ctx + 0x234))[i];                               if (e != 0) e->RqState(SLib_instance::IS_3);                                        }                                                                                   }
extern "C" void fn_801C0A98(char* self, long kind, char* ctx) {
    SLib_fade_inst_* o = (SLib_fade_inst_*)self;
    if (FADE_INS->curve == 0) {
        return;
    }
    switch (kind) {
    case 0:
        o->state = 0;
        o->pos = FADE_INS->curve[0];
        o->value = FADE_LEVEL(FADE_INS->curve, o->pos);
        *(long*)(ctx + 0x78) += o->value;
        break;
    case 2:
        if (o->state != 0) {
            break;
        }
        o->state = 1;
        o->pos = FADE_INS->curve[0];
        o->value = FADE_LEVEL(FADE_INS->curve, o->pos);
        FADE_STOP_ALL(ctx)
        break;
    case 1:
        switch (*(long*)(ctx + 0x14)) {
        case 0:
            o->state = 0;
            *(long*)(ctx + 0x78) += o->value;
            break;
        case 3:
            if (o->state == 0) {
                o->state = 1;
                o->pos = FADE_INS->curve[0];
                o->value = FADE_LEVEL(FADE_INS->curve, o->pos);
                *(long*)(ctx + 0x78) += o->value;
                FADE_STOP_ALL(ctx)
            } else if (o->state == 1) {
                float delta;
                float time = FADE_INS->time;
                if (time) {
                    delta = *(float*)(*(char**)(ctx + 0x04) + 0x9D0) * ((FADE_INS->curve[1] - FADE_INS->curve[0]) / time);
                } else {
                    delta = *(float*)(*(char**)(ctx + 0x04) + 0x9D0);
                }
                o->pos = o->pos + delta;
                o->value = FADE_LEVEL(FADE_INS->curve, o->pos);
                if (o->pos >= FADE_INS->curve[1] || o->value <= FADE_LEVEL(FADE_INS->curve, FADE_INS->curve[1])) {
                    o->pos = FADE_INS->curve[1];
                    o->value = FADE_LEVEL(FADE_INS->curve, o->pos);
                    o->state = 2;
                    fn_801CD898(ctx);
                } else {
                    FADE_STOP_ALL(ctx)
                }
                *(long*)(ctx + 0x78) += o->value;
            }
            break;
        case 4:
            *(long*)(ctx + 0x78) += o->value;
            break;
        case 1:
        case 2:
            o->state = 0;
            *(long*)(ctx + 0x78) += o->value;
            break;
        }
        break;
    }
}
#undef FADE_STOP_ALL
#undef FADE_LEVEL
#undef FADE_INS

// ---- 0x801C0E84: deleting-style free (flag > 0 frees the object)
extern "C" void* fn_801C0E84(char* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C0ED4: constructor of the (vtable lbl_8044F4EC) object
extern "C" void* fn_801C0ED4(char* self) {
    fn_801BDF08(self);
    *(void**)self = (void*)lbl_8044F4EC;
    *(unsigned long*)(self + 0x0C) = 5000;
    *(unsigned long*)(self + 0x10) = 0;
    *(unsigned long*)(self + 0x14) = 0;
    *(short*)(self + 0x06) = 0x18;
    *(short*)(self + 0x04) = 2;
    *(unsigned long*)(self + 0x08) = 0;
    return self;
}

// ---- 0x801C0F38: destructor of the (vtable lbl_8044F4EC) object, flag > 0 frees
extern "C" void* fn_801C0F38(char* self, short flag) {
    if (self != 0) {
        void* curve = *(void**)(self + 0x14);
        *(void**)self = (void*)lbl_8044F4EC;
        if (curve != 0) {
            MTH_CurveDestroyFile__FP12MTH_tt_Curve(curve);
        }
        *(void**)(self + 0x14) = 0;
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x801C0FB4: u_GetRAMSize of the curve object (base 0x18)
extern "C" unsigned long fn_801C0FB4(char* self, unsigned long n) {
    unsigned long r = 0x18;
    if (n != 0) {
        void* curve = *(void**)(self + 0x14);
        if (curve != 0) r = fn_801D3548(curve, 1) + 0x18;
    }
    return r;
}

// ---- 0x801C0FF8: filter-style loader (frequency, Q and curve)
extern "C" void fn_801C0FF8(char* self, unsigned char** pp, unsigned long n) {
    unsigned long gain = fn_8002CCDC(pp, 2, 0, 0);
    *(unsigned long*)(self + 0x0C) = gain;
    if (n == 0) {
        *(unsigned long*)(self + 0x0C) = LPF_ConvertGainToFc__4SLibFl(gain);
    }
    unsigned long id = fn_8002CCDC(pp, 2, 0, 0);
    fn_800312A4(id, self + 0x14, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    if (n >= 2) {
        *(unsigned long*)(self + 0x08) = fn_8002CCDC(pp, 2, 0, 0);
        *(unsigned long*)(self + 0x10) = fn_8002CCDC(pp, 2, 0, 0);
    }
}

// ---- 0x801C10B4: SLib_insert_filter::po_Duplicate()
extern "C" void* po_Duplicate__18SLib_insert_filterFv(char* self) {
    unsigned long* t = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    void* obj = SLib_HeapAlloc(heap, 0x18, t);
    if (obj != 0) {
        obj = fn_801C0ED4((char*)obj);
    }
    ((SLib_insert_dup_base*)obj)->CopyFrom(self);
    return obj;
}

// ---- 0x801C1150: SLib_insert_filter::Copy(SLib_insert*)
extern "C" void Copy__18SLib_insert_filterFP11SLib_insert(char* self, char* src) {
    void* old = *(void**)(self + 0x14);
    *(unsigned long*)(self + 0x0C) = *(unsigned long*)(src + 0x0C);
    if (old != 0) {
        MTH_CurveDestroyFile__FP12MTH_tt_Curve(old);
    }
    void* curve = *(void**)(src + 0x14);
    *(void**)(self + 0x14) = curve;
    if (curve != 0) {
        LOA_AddRefToAddress__FPvl(curve, 1);
    }
    *(unsigned long*)(self + 0x08) = *(unsigned long*)(src + 0x08);
    *(unsigned long*)(self + 0x10) = *(unsigned long*)(src + 0x10);
}

// ---- 0x801C11C0: SLib_insert_instance_filter::SLib_insert_instance_filter(SLib_insert*)
extern "C" void* __ct__27SLib_insert_instance_filterFP11SLib_insert(char* self, char* owner) {
    SLib_fade_inst_* o = (SLib_fade_inst_*)self;
    o->vptr = lbl_8044F4D8;
    o->ins = owner;
    o->flags = 2;
    o->flags |= 1;
    return self;
}

// ---- 0x801C11E0: SLib_insert_instance_filter::Notify(te_Notification, void*, unsigned long)
// notification 0 sets bit 0x100 of the notified object; notification 1 recomputes the filter's level.
extern "C" void Notify__27SLib_insert_instance_filterFQ220SLib_insert_instance15te_NotificationPvUl(char* self, long notif, void* data, unsigned long sl) {
    char* pv = (char*)data;
    switch (notif) {
    case 0:
        *(unsigned long*)(pv + 0x08) |= 0x100;
        break;
    case 1: {
        long it;
        float bal;
        unsigned long fc;
        unsigned long cbFc;
        void* lib = (void*)sl;
        if (*(void**)(*(char**)(self + 0x08) + 0x14) != 0) {
            float fsum;
            float wsum = 0.0f;
            it = 0;
            fsum = wsum;
            unsigned long mask = GetOutputFromRouting__4SLibFUl(lib, *(unsigned long*)(pv + 0x19C));
            for (char* micro = (char*)GetNextActiveMicro__4SLibFRl(lib, &it); micro != 0;
                 micro = (char*)GetNextActiveMicro__4SLibFRl(lib, &it)) {
                if (mask & (1 << *(long*)(micro + 0x04))) {
                    float r = ProcessFilter__27SLib_insert_instance_filterFP13SLib_instancelPf(self, pv, *(long*)(micro + 0x04), &bal);
                    SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, bal);
                    fsum = r * bal + fsum;
                    wsum = wsum + bal;
                }
            }
            if (wsum) {
                fc = (long)(0.5f + fsum / wsum);
                SLib_Clamp<unsigned long>(fc, 50, 20000);
            } else {
                fc = *(unsigned long*)(*(char**)(self + 0x08) + 0x0C);
            }
        } else {
            fc = *(unsigned long*)(*(char**)(self + 0x08) + 0x0C);
        }
        if (*(unsigned long*)(*(char**)(self + 0x08) + 0x08) & 0x80000000) {
            FilterCb cb = *(FilterCb*)((char*)lbl_8054E004 + 0xA34);
            cbFc = cb ? cb(pv) : 0;
            if (cbFc != 0) {
                SLib_Clamp<unsigned long>(cbFc, *(unsigned long*)(*(char**)(self + 0x08) + 0x10), 20000);
            }
            if (*(unsigned long*)(pv + 0x7C) != 0) {
                *(unsigned long*)(pv + 0x7C) = *(unsigned long*)(pv + 0x7C) < cbFc ? *(unsigned long*)(pv + 0x7C) : cbFc;
            } else {
                *(unsigned long*)(pv + 0x7C) = cbFc;
            }
        }
        if (*(unsigned long*)(pv + 0x7C) != 0) {
            *(unsigned long*)(pv + 0x7C) = *(unsigned long*)(pv + 0x7C) < fc ? *(unsigned long*)(pv + 0x7C) : fc;
        } else {
            *(unsigned long*)(pv + 0x7C) = fc;
        }
        char* grp = (char*)GetGroupInsert__4SLibFUll(lib, *(unsigned long*)(pv + 0x19C), 1);
        if (grp != 0) {
            unsigned long v = *(unsigned long*)(pv + 0x7C);
            float g8 = *(float*)(grp + 0x08);
            unsigned long g0c = *(unsigned long*)(grp + 0x0C);
            float lerp = g8 * ((float)g0c - (float)v) + (float)v;
            *(unsigned long*)(pv + 0x7C) = (long)(0.5f + lerp);
        }
        break;
    }
    }
}

// ---- 0x801C1498: SLib_insert_instance_filter::ProcessFilter(SLib_instance*, long, float*)
// Returns the filter level for one micro: distance from the set-instance offset to the orientation point,
// clamped to the curve range and interpolated; *out receives 1/distance.
extern "C" float ProcessFilter__27SLib_insert_instance_filterFP13SLib_instancelPf(char* self, char* inst, long idx, float* out) {
    *out = 0.0f;
    if (*(float**)(*(char**)(self + 0x08) + 0x14) == 0) {
        return (float)*(unsigned long*)(*(char**)(self + 0x08) + 0x0C);
    }
    float* ori = (float*)pt_GetMicroOrientation__4SLibFl(*(void**)(inst + 0x04), idx);
    if (ori == 0) {
        return 0.0f;
    }
    float pos[3];
    CalcOffset__17SLib_set_instanceFP14MTH_tt_Vector3lUl(inst, pos, idx, 0xFFFFFFFFUL);
    float p[3];
    float d[3];
    SLIB_VEC_ADD(p, pos, inst + 0xD8);       // p = pos + inst->position
    SLIB_VEC_SUB(d, p, ori);                 // d = p - micro position
    float mag = PSVECMag(d);
    if (mag < 1e-5f) {
        mag = 1e-5f;
    }
    *out = 1.0f / mag;
    float* curve = *(float**)(*(char**)(self + 0x08) + 0x14);
    if (mag < curve[0]) {
        mag = curve[0];
    } else if (mag > curve[1]) {
        mag = curve[1];
    }
    return MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, mag);
}

// ---- 0x801C15D4: SLib_insert_instance_filter::~SLib_insert_instance_filter(), flag > 0 frees
extern "C" void* __dt__27SLib_insert_instance_filterFv(char* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C1624: SLib_insert_gain::SLib_insert_gain()
extern "C" void* __ct__16SLib_insert_gainFv(char* self) {
    fn_801BDF08(self);
    *(void**)self = (void*)lbl_8044F51C;
    *(unsigned long*)(self + 0x0C) = 0;
    *(short*)(self + 0x06) = 7;
    return self;
}

// ---- 0x801C1670: SLib_insert_gain::~SLib_insert_gain(), flag > 0 frees
extern "C" void* __dt__16SLib_insert_gainFv(char* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C16C0: SLib_insert_gain::u_GetRAMSize(unsigned long) const
extern "C" unsigned long fn_801C16C0(char* self, unsigned long n) {
    return 0x10;
}

// ---- 0x801C16C8: SLib_insert_gain::po_Duplicate()
extern "C" void* po_Duplicate__16SLib_insert_gainFv(char* self) {
    unsigned long* t = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    void* obj = SLib_HeapAlloc(heap, 0x10, t);
    if (obj != 0) {
        obj = __ct__16SLib_insert_gainFv((char*)obj);
    }
    ((SLib_insert_dup_base*)obj)->CopyFrom(self);
    return obj;
}

// ---- 0x801C1764: SLib_insert_gain::Copy(SLib_insert*)
extern "C" void Copy__16SLib_insert_gainFP11SLib_insert(char* self, char* src) {
    *(unsigned long*)(self + 0x0C) = *(unsigned long*)(src + 0x0C);
}

// ---- 0x801C1770: loads one field of the object from the stream
extern "C" void fn_801C1770(char* self, unsigned char** pp) {
    *(unsigned long*)(self + 0x0C) = fn_8002CCDC(pp, 2, 0, 0);
}

// ---- 0x801C17B0: ctor (vtable lbl_8044F508), stores owner and flags
extern "C" void* fn_801C17B0(char* self, char* owner) {
    *(void**)self = (void*)lbl_8044F508;
    *(void**)(self + 0x08) = owner;
    *(unsigned long*)(self + 0x04) = 2;
    return self;
}

// ---- 0x801C17CC: accumulates owner field 0x0C into the accumulator at +0x78 (only for kind 1)
extern "C" void fn_801C17CC(char* self, long kind, char* acc) {
    if (kind != 1) return;
    char* owner = *(char**)(self + 0x08);
    *(unsigned long*)(acc + 0x78) = *(unsigned long*)(acc + 0x78) + *(unsigned long*)(owner + 0x0C);
}
