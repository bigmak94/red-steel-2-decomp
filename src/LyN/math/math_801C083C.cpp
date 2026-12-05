// SLib insert (sound-library effect inserts): fade/gain/filter insert objects, engine 0x801C083C-0x801C17EC (packet D0227).
// Common layout: +0x00 vptr, +0x04 u32 flags (bit0 active, bit1, bit2), +0x06 u16 type, +0x08 owner SLib_instance*.
// fadein: +0x0C MTH_tt_Curve* (curve), +0x10 float fade time. fadeout: same, the curve at +0x0C, the float at +0x10.
// filter: +0x0C u32 freq, +0x10 u32 Q, +0x14 MTH_tt_Curve*. gain: +0x0C u32 level.
// po_Duplicate builds a fresh object of the same type, then calls its vtable slot 4 (+0x10) with (new, source).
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
extern "C" void fn_801CD898(void* self, float t);

class SLib_instance {
public:
    enum te_InstanceState { IS_0, IS_1, IS_2, IS_3, IS_4 };
    void RqState(te_InstanceState s);
};

typedef void (*SLib_DupFn)(void* self, void* src);
typedef long (*FilterCb)(char* pv);

// vtable view of the insert objects: slot 4 (+0x10) is the copy-from-source virtual.
class SLib_insert_dup_base {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void CopyFrom(void* src);
};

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
// NONMATCHING: 78% logic verified; paired-single vector math scheduled differently, stack frame size differs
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
// NONMATCHING: 68% logic verified; register/block layout of the type-table lookup and the vtable call differ
extern "C" void* po_Duplicate__18SLib_insert_fadeinFv(char* self) {
    void* info;
    unsigned long k = 0;
    void* p = fn_802CC540(0);
    if (p != 0) {
        k = *(unsigned long*)((char*)p + *(unsigned long*)((char*)lbl_804A807C + 0x388) * 4);
    }
    info = *(void**)((char*)lbl_804A807C + k * 0x2C + 0x3C);
    void* obj = fn_800400DC(lbl_804A807C, 0x14, info);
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

// ---- 0x801C09FC: curve-driven helper object (vtable lbl_8044F4A8)
// NONMATCHING: 77% logic verified; frame size and the float-to-long conversion order differ
extern "C" void* fn_801C09FC(char* self, char* src) {
    *(unsigned long*)(self + 0x04) = 0;
    *(void**)self = (void*)lbl_8044F4A8;
    *(void**)(self + 0x08) = src;
    *(unsigned long*)(self + 0x0C) = 0;
    *(float*)(self + 0x14) = lbl_8054F060;
    *(unsigned long*)(self + 0x10) = 0;
    void* curve = *(void**)(src + 0x0C);
    if (curve != 0) {
        float f = *(float*)curve;
        *(float*)(self + 0x14) = f;
        f = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(curve, f);
        *(long*)(self + 0x10) = (long)(lbl_8054F258 * f + lbl_8054F0DC);
    }
    *(unsigned long*)(self + 0x04) = 0x1 | 0x2 | 0x4;
    return self;
}

// ---- 0x801C0A98: per-tick fade update. kind 0 = set level, 2 = start fade (children to state 3),
// 1 = tick by owner rate, state machine on ctx+0x14 (ctx = SLib_instance, +0x78 accumulator).
#define FADE_CURVE (*(void**)(owner + 0x0C))
// NONMATCHING: 76% logic verified; branch layout of the kind switch and the state-3 path differ
extern "C" void fn_801C0A98(char* self, long kind, char* ctx) {
    char* owner = *(char**)(self + 0x08);
    if (FADE_CURVE == 0) {
        return;
    }
    if (kind == 0) {
        *(unsigned long*)(self + 0x0C) = 0;
        *(float*)(self + 0x14) = *(float*)FADE_CURVE;
        *(long*)(self + 0x10) = (long)(lbl_8054F258 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(FADE_CURVE, *(float*)FADE_CURVE) + lbl_8054F0DC);
        *(unsigned long*)(ctx + 0x78) = *(unsigned long*)(ctx + 0x78) + *(unsigned long*)(self + 0x10);
    } else if (kind == 2) {
        if (*(unsigned long*)(self + 0x0C) != 0) {
            return;
        }
        *(unsigned long*)(self + 0x0C) = 1;
        *(float*)(self + 0x14) = *(float*)FADE_CURVE;
        *(long*)(self + 0x10) = (long)(lbl_8054F258 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(FADE_CURVE, *(float*)FADE_CURVE) + lbl_8054F0DC);
        if (*(void**)(ctx + 0x230) != 0) {
            ((SLib_instance*)*(void**)(ctx + 0x230))->RqState(SLib_instance::IS_3);
            return;
        }
        if (*(void**)(ctx + 0x234) != 0) {
            for (unsigned long i = 0; i < fn_801CF12C(ctx); i++) {
                void* e = ((void**)*(void**)(ctx + 0x234))[i];
                if (e != 0) {
                    ((SLib_instance*)e)->RqState(SLib_instance::IS_3);
                }
            }
        }
    } else if (kind == 1) {
        unsigned long st = *(unsigned long*)(ctx + 0x14);
        if (st - 1 <= 1 || st == 0) {
            *(unsigned long*)(self + 0x0C) = 0;
            *(unsigned long*)(ctx + 0x78) = *(unsigned long*)(ctx + 0x78) + *(unsigned long*)(self + 0x10);
        } else if (st == 3) {
            unsigned long c = *(unsigned long*)(self + 0x0C);
            if (c == 0) {
                *(unsigned long*)(self + 0x0C) = 1;
                *(float*)(self + 0x14) = *(float*)FADE_CURVE;
                *(long*)(self + 0x10) = (long)(lbl_8054F258 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(FADE_CURVE, *(float*)FADE_CURVE) + lbl_8054F0DC);
                *(unsigned long*)(ctx + 0x78) = *(unsigned long*)(ctx + 0x78) + *(unsigned long*)(self + 0x10);
                if (*(void**)(ctx + 0x230) != 0) {
                    ((SLib_instance*)*(void**)(ctx + 0x230))->RqState(SLib_instance::IS_3);
                    return;
                }
                if (*(void**)(ctx + 0x234) != 0) {
                    for (unsigned long i = 0; i < fn_801CF12C(ctx); i++) {
                        void* e = ((void**)*(void**)(ctx + 0x234))[i];
                        if (e != 0) {
                            ((SLib_instance*)e)->RqState(SLib_instance::IS_3);
                        }
                    }
                }
            } else if (c == 1) {
                float delta;
                if (*(float*)(owner + 0x10) != lbl_8054F060) {
                    delta = *(float*)(*(char**)(ctx + 0x04) + 0x9D0) * ((*(float*)((char*)FADE_CURVE + 0x04) - *(float*)FADE_CURVE) / *(float*)(owner + 0x10));
                } else {
                    delta = *(float*)(*(char**)(ctx + 0x04) + 0x9D0);
                }
                *(float*)(self + 0x14) = *(float*)(self + 0x14) + delta;
                *(long*)(self + 0x10) = (long)(lbl_8054F258 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(FADE_CURVE, *(float*)(self + 0x14)) + lbl_8054F0DC);
                bool playing = false;
                if (*(float*)(self + 0x14) < *(float*)((char*)FADE_CURVE + 0x04)) {
                    long v = (long)(lbl_8054F258 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(FADE_CURVE, *(float*)((char*)FADE_CURVE + 0x04)) + lbl_8054F0DC);
                    if (*(long*)(self + 0x10) > v) {
                        playing = true;
                    }
                }
                if (playing) {
                    if (*(void**)(ctx + 0x230) != 0) {
                        ((SLib_instance*)*(void**)(ctx + 0x230))->RqState(SLib_instance::IS_3);
                    } else if (*(void**)(ctx + 0x234) != 0) {
                        for (unsigned long i = 0; i < fn_801CF12C(ctx); i++) {
                            void* e = ((void**)*(void**)(ctx + 0x234))[i];
                            if (e != 0) {
                                ((SLib_instance*)e)->RqState(SLib_instance::IS_3);
                            }
                        }
                    }
                } else {
                    *(float*)(self + 0x14) = *(float*)((char*)FADE_CURVE + 0x04);
                    *(unsigned long*)(self + 0x0C) = 2;
                    float ip = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(FADE_CURVE, *(float*)((char*)FADE_CURVE + 0x04));
                    *(long*)(self + 0x10) = (long)(lbl_8054F258 * ip + lbl_8054F0DC);
                    fn_801CD898(ctx, ip);
                }
                *(unsigned long*)(ctx + 0x78) = *(unsigned long*)(ctx + 0x78) + *(unsigned long*)(self + 0x10);
            }
        } else if (st == 4) {
            *(unsigned long*)(ctx + 0x78) = *(unsigned long*)(ctx + 0x78) + *(unsigned long*)(self + 0x10);
        }
    }
}
#undef FADE_CURVE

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
// NONMATCHING: 68% logic verified; register/block layout of the type-table lookup and the vtable call differ
extern "C" void* po_Duplicate__18SLib_insert_filterFv(char* self) {
    void* info;
    unsigned long k = 0;
    void* p = fn_802CC540(0);
    if (p != 0) {
        k = *(unsigned long*)((char*)p + *(unsigned long*)((char*)lbl_804A807C + 0x388) * 4);
    }
    info = *(void**)((char*)lbl_804A807C + k * 0x2C + 0x3C);
    void* obj = fn_800400DC(lbl_804A807C, 0x18, info);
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
// NONMATCHING: 87% stores match; one extra stack/register temporary in the ctor layout
extern "C" void* __ct__27SLib_insert_instance_filterFP11SLib_insert(char* self, char* owner) {
    *(void**)self = (void*)lbl_8044F4D8;
    *(void**)(self + 0x08) = owner;
    *(unsigned long*)(self + 0x04) = 0x2 | 0x1;
    return self;
}

// ---- 0x801C11E0: SLib_insert_instance_filter::Notify(te_Notification, void*, unsigned long)
// notification 0 sets bit 0x100 of the notified object; notification 1 recomputes the filter's level.
// NONMATCHING: 89% logic verified; register allocation and clamp block order differ
extern "C" void Notify__27SLib_insert_instance_filterFQ220SLib_insert_instance15te_NotificationPvUl(char* self, long notif, char* pv, unsigned long sl) {
    if (notif == 0) {
        *(unsigned long*)(pv + 0x08) = *(unsigned long*)(pv + 0x08) | 0x100;
        return;
    }
    if (notif != 1) {
        return;
    }
    char* ins = *(char**)(self + 0x08);
    unsigned long localC;
    long localRef;
    if (*(unsigned long*)(ins + 0x14) != 0) {
        float f29 = lbl_8054F060;
        float f30 = f29;
        localRef = 0;
        unsigned long mask = GetOutputFromRouting__4SLibFUl((void*)sl, *(unsigned long*)(pv + 0x19C));
        char* micro = (char*)GetNextActiveMicro__4SLibFRl((void*)sl, &localRef);
        while (micro != 0) {
            if ((mask & (1UL << *(unsigned long*)(micro + 0x04))) != 0) {
                float tmp;
                float r = ProcessFilter__27SLib_insert_instance_filterFP13SLib_instancelPf(self, pv, *(long*)(micro + 0x04), &tmp);
                SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, tmp);
                f30 = r * tmp + f30;
                f29 = f29 + tmp;
            }
            micro = (char*)GetNextActiveMicro__4SLibFRl((void*)sl, &localRef);
        }
        if (f29 != lbl_8054F060) {
            localC = (unsigned long)(long)(lbl_8054F0DC + f30 / f29);
            SLib_Clamp<unsigned long>(localC, 50UL, 20000UL);
        } else {
            localC = *(unsigned long*)(ins + 0x0C);
        }
    } else {
        localC = *(unsigned long*)(ins + 0x0C);
    }
    if ((*(unsigned long*)(ins + 0x08) & 0x80000000UL) != 0) {
        char* obj = (char*)lbl_8054E004;
        FilterCb cb = *(FilterCb*)(obj + 0xA34);
        unsigned long local8 = 0;
        if (cb != 0) {
            local8 = (unsigned long)cb(pv);
        }
        if (local8 != 0) {
            SLib_Clamp<unsigned long>(local8, *(unsigned long*)(ins + 0x10), 20000UL);
        }
        unsigned long cur = *(unsigned long*)(pv + 0x7C);
        if (cur != 0) {
            *(unsigned long*)(pv + 0x7C) = (cur < local8) ? cur : local8;
        } else {
            *(unsigned long*)(pv + 0x7C) = local8;
        }
    }
    unsigned long cur2 = *(unsigned long*)(pv + 0x7C);
    if (cur2 != 0) {
        *(unsigned long*)(pv + 0x7C) = (cur2 < localC) ? cur2 : localC;
    } else {
        *(unsigned long*)(pv + 0x7C) = localC;
    }
    char* grp = (char*)GetGroupInsert__4SLibFUll((void*)sl, *(unsigned long*)(pv + 0x19C), 1L);
    if (grp != 0) {
        unsigned long v = *(unsigned long*)(pv + 0x7C);
        float g8 = *(float*)(grp + 0x08);
        unsigned long g0c = *(unsigned long*)(grp + 0x0C);
        float lerp = g8 * ((float)g0c - (float)v) + (float)v;
        *(unsigned long*)(pv + 0x7C) = (unsigned long)(long)(lbl_8054F0DC + lerp);
    }
}

// ---- 0x801C1498: SLib_insert_instance_filter::ProcessFilter(SLib_instance*, long, float*)
// Returns the filter level for one micro: distance from the set-instance offset to the orientation point,
// clamped to the curve range and interpolated; *out receives 1/distance.
extern "C" float ProcessFilter__27SLib_insert_instance_filterFP13SLib_instancelPf(char* self, char* inst, long idx, float* out) {
    *out = lbl_8054F060;
    char* ins = *(char**)(self + 0x08);
    if (*(unsigned long*)(ins + 0x14) == 0) {
        return (float)*(unsigned long*)(ins + 0x0C);
    }
    float* ori = (float*)pt_GetMicroOrientation__4SLibFl(*(void**)(inst + 0x04), idx);
    if (ori == 0) {
        return lbl_8054F060;
    }
    float pos[3];
    CalcOffset__17SLib_set_instanceFP14MTH_tt_Vector3lUl(inst, pos, idx, 0xFFFFFFFFUL);
    float p[3];
    p[0] = pos[0] + *(float*)(inst + 0xD8);
    p[1] = pos[1] + *(float*)(inst + 0xDC);
    p[2] = pos[2] + *(float*)(inst + 0xE0);
    float d[3];
    d[0] = p[0] - ori[0];
    d[1] = p[1] - ori[1];
    d[2] = p[2] - ori[2];
    float mag = PSVECMag(d);
    if (mag < lbl_8054F430) {
        mag = lbl_8054F430;
    }
    *out = lbl_8054F078 / mag;
    float* curve = *(float**)(ins + 0x14);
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
// NONMATCHING: 68% logic verified; register/block layout of the type-table lookup and the vtable call differ
extern "C" void* po_Duplicate__16SLib_insert_gainFv(char* self) {
    void* info;
    unsigned long k = 0;
    void* p = fn_802CC540(0);
    if (p != 0) {
        k = *(unsigned long*)((char*)p + *(unsigned long*)((char*)lbl_804A807C + 0x388) * 4);
    }
    info = *(void**)((char*)lbl_804A807C + k * 0x2C + 0x3C);
    void* obj = fn_800400DC(lbl_804A807C, 0x10, info);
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
