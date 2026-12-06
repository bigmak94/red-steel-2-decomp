// EVE track/param teardown, track allocation, track loading and rank helpers, packet D0537: 0x801933F0-0x801954AC.
// Layouts from the asm (raw offsets):
//   EVE_tt_ListTracks (0x2C): +0x00 EVE_tt_Track* tracks (stride 0x20, count +0x04), +0x08 flags (0x2 signal tracks,
//     0x20 specific-loaded), +0x10 EVE_tt_ListSignalTracks*, +0x14 load result, +0x1C EVE_tt_Pair* (stride 8, count +0x20),
//     +0x24 heap block, +0x28 EVE_tt_ObjArray*.
//   EVE_tt_Track (0x20): +0x00 items, +0x04 AllocTrackSpecific block (0xE8), +0x0C u8 kind (0x15 = specific block).
//   EVE_tt_Param (0x1C): +0x00 float, +0x04 u16, +0x06 u16 flags (0x8 = extended block at +0x14), +0x0C, +0x14, +0x18 float.
//   EVE_tt_ParamSub (0x20): +0x08 count, +0x0C EVE_tt_Param* (stride 0x1C), +0x1C void*.
#include "LyN/lyn.h"

struct EVE_tt_ListSignalTracks { unsigned short u0; unsigned long count4; void* items8; };
struct EVE_tt_ListParams;
struct EVE_tt_BaseEvent {
    unsigned short kind0;
    unsigned short flags2;       // +0x02 bit 0x10 = direct value, bit 0x100 = curve
    float f4;                    // +0x04 (value / u32 colour; vec.x for vector events)
    char pad8[8];
    void* p10;                   // +0x10 curve (4 floats)
    char pad14[8];
};
struct MTH_tt_Curve;
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
struct MTH_tt_Vector3;
// Virtual slots of the Modifier object: vtable slot address = 8 + 4 * index.
struct EVE_tt_ModVirt {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35(unsigned long a, unsigned long b);
    virtual void f36(unsigned long a, float b);
    virtual void f37(unsigned long a, MTH_tt_Vector3* b);
};


struct EVE_tt_Track {
    char* items;                 // +0x00
    void* p04;                   // +0x04
    unsigned short count8;       // +0x08
    unsigned short flagsA;       // +0x0A
    unsigned char kindC;         // +0x0C
    unsigned char pad0d;
    unsigned char chanE;         // +0x0E
    unsigned char b0f;           // +0x0F
    unsigned long u10;           // +0x10 flags word (bit 0 = indexed value, bits 16.. type, 1.. index)
    unsigned long u14;           // +0x14 object / universe key
    unsigned long u18;           // +0x18 bit 31 = use u1c for the flag test
    unsigned short u1c;          // +0x1C
    unsigned short u1e;          // +0x1E object id
};
struct EVE_tt_RefNode { char pad0[4]; unsigned long o4; char pad8[0x18]; EVE_tt_RefNode* p20; };
struct EVE_tt_Item {             // record returned by fn_80196688
    unsigned short k0;
    unsigned short flags2;       // +0x02
    void* p4;                    // +0x04 (its first halfword is read as u16 for kind 0xC)
    EVE_tt_RefNode* p8;          // +0x08
    char pad0c[0x14];
};
struct SCR { static void ChangeReferenceNodes(unsigned long* p, OBJ* a, OBJ* b); };
struct TOOarray;
struct ViD {
    void* po_ModifierFindByWorldID(unsigned short type, unsigned long idx);
    void* po_ModifierFindByID(TOOarray* table, unsigned short type, unsigned long idx);
};
struct SKL {
    unsigned long u32_GetBoneRank(OBJ* o) const;
};
struct EVE_tt_Param {
    float f00;
    unsigned short u4;
    unsigned short u6;           // +0x06 bit 0x8 = extended block present
    OBJ* o08;                    // +0x08
    void* c0c;                   // +0x0C
    unsigned long rank10;        // +0x10 bone rank (-1 = none)
    void* p14;                   // +0x14 extended block (0x28 bytes)
    float f18;
};
struct EVE_tt_ObjArray;
struct EVE_tt_ListParams {
    OBJ* obj0;                   // +0x00
    unsigned long u4;            // +0x04 (2 after init)
    unsigned long count8;        // +0x08
    EVE_tt_Param* params;        // +0x0C (stride 0x1C, OBJ* at +8)
    char pad10[0xc];
    EVE_tt_ObjArray* p1c;        // +0x1C
};
struct EVE_tt_ParamSub {
    unsigned long u0;
    unsigned long u4;            // set to 2 on create
    unsigned long count8;
    EVE_tt_Param* params;        // +0x0C
    char pad10[0xc];
    void* p1c;
};
struct EVE_tt_ObjArray {
    unsigned long count;         // +0x00
    void* items;                 // +0x04
    OBJ* po_GetObjById(unsigned long id);
    unsigned short u16_AddAndGetObjId(OBJ* o, unsigned long n);
    void EmptyContent();
};
struct EVE_tt_Pair { unsigned short k0; unsigned short k2; void* p4; };
struct EVE_tt_ListTracks {
    EVE_tt_Track* tracks;        // +0x00
    unsigned long count4;        // +0x04
    unsigned long flags8;        // +0x08
    char pad0c[4];
    EVE_tt_ListSignalTracks* sig10;   // +0x10
    unsigned long u14;           // +0x14
    char pad18[4];
    EVE_tt_Pair* arr1c;          // +0x1C
    unsigned long count20;       // +0x20
    void* p24;                   // +0x24
    EVE_tt_ObjArray* p28;        // +0x28
};

extern char lbl_804A807C[0x480];            // engine heap (alloc fn_8001CBD8, free fn_800403C4)
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_80031E0C();
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" long fn_80196A5C(EVE_tt_Track* tr);
extern "C" EVE_tt_Item* fn_80196688(EVE_tt_Track* tr, unsigned short k);
extern "C" char* fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern ViD* lbl_8054DD84;
extern "C" void fn_80087AA4(void* p, EVE_tt_ListTracks* lt);
extern "C" void fn_801972F8(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_Param* p);
extern "C" void fn_80193F10(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p);
extern "C" void fn_801942C8(EVE_tt_ListParams* lp, EVE_tt_ListTracks* lt);
extern "C" void fn_8006E25C(ViD* universe, unsigned long key, float v);
extern "C" void fn_8006E2D8(ViD* universe, unsigned long key, MTH_tt_Vector3* v);
extern "C" void fn_8006E1B8(ViD* universe, unsigned long key, unsigned long c);
unsigned long ABGR_u32_Interpol2Colors(unsigned long a, unsigned long b, float t);

extern "C" unsigned long* fn_80190D94(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
extern "C" unsigned long* fn_801930C4(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
extern "C" unsigned long* fn_8018FA44(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
extern "C" unsigned long* fn_8019080C(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
extern "C" unsigned long* fn_801911C8(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
extern "C" unsigned long* fn_801B0634(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
extern "C" unsigned long* fn_8018A964(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
extern "C" unsigned long* fn_80191F68(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
class EVE {
public:
    static void ValueEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p);
    static void ChangeReferenceTrl(EVE_tt_ListParams* lp, EVE_tt_ListTracks* lt, OBJ* a, OBJ* b);
    static void DestroyContentTrl(EVE_tt_ListTracks* lt);
    static void DestroySpecificContentTrl(EVE_tt_ListTracks* lt);
    static void DestroySpecificContentTrl_Cinematic(EVE_tt_ListTracks* lt);
    static void DestroyTrackTrl(EVE_tt_Track* tr, EVE_tt_ListTracks* lt);
    static void RemoveListSignalTracks(EVE_tt_ListTracks* lt);
    static void AnimationEvent_DestroyPlayer(EVE_tt_ListTracks* lt, EVE_tt_Param* p, EVE_tt_Track* tr);
    static void CreateExtendedParam(EVE_tt_Param* p);
    static void GetRankObjTrl(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, OBJ* o, unsigned long& a, unsigned long& b, unsigned long& c);
    static void GetRankChannelTrl(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned short ch, unsigned long& a, unsigned long& b, unsigned long& c);
    static unsigned long* pu32_LoadEventTrl(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned long* pu);
    static unsigned long* pu32_LoadTrlSpecific(EVE_tt_Track* tr, unsigned long* pu);
    static void LoadTrl(EVE_tt_ListTracks* lt, unsigned long* pu);
    static unsigned long* CameraEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* MorphingEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* ValueEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* CommentEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* ActionEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* AnimSnapEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* SnapEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* DialogEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* AFXEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short i, unsigned long* pu, unsigned short* out);
    static unsigned long* DialogTrack_pu32_Load(EVE_tt_Track* tr, unsigned long* pu);
    static void SetSpecific(EVE_tt_ListTracks* lt);
    static unsigned long* pu32_LoadListSignalTracks(unsigned long* cur, EVE_tt_ListSignalTracks& l);
    static unsigned long* pu32_LoadSpecific(EVE_tt_ListTracks* lt, unsigned long* pu);
};

// ---- 0x801933F0 ----
// NONMATCHING: 91% per-kind float/vector/colour lerp: paired-single asm and register order differ
void EVE::ValueEvent_Play(EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p) {
    char* rec;
    if (p->u4 == tr->count8 - 2) {
        rec = tr->items;
    } else {
        rec = (char*)ev + 0x14;
    }
    float t = 0.0f;
    if (p->f18 != 0.0f) t = p->f00 / p->f18;
    if (ev->flags2 & 0x100) {
        ((float*)ev->p10)[2] = 0.0f;
        ((float*)ev->p10)[0] = 0.0f;
        ((float*)ev->p10)[3] = 1.0f;
        ((float*)ev->p10)[1] = 1.0f;
        t = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)ev->p10, t);
    }
    if (tr->kindC == 7) {
        float v;
        if (ev->flags2 & 0x10) {
            v = ev->f4;
        } else {
            float rf4 = *(float*)(rec + 4);
            float lerp = (1.0f - t) * ev->f4 + rf4 * t;
            float a = (float)__fsel(t - 1.0f, rf4, lerp);
            v = (float)__fsel(t, a, ev->f4);
        }
        if (p->c0c != 0) {
            ((EVE_tt_ModVirt*)p->c0c)->f36(tr->u14, v);
        } else {
            fn_8006E25C(lbl_8054DD84, tr->u14, v);
        }
    } else if (tr->kindC == 9) {
        MTH_tt_Vector3 tmp;
        if (ev->flags2 & 0x10) {
            MTH_M_VecCopy(&tmp, (MTH_tt_Vector3*)((char*)ev + 4));
        } else if (t < 0.0f) {
            MTH_M_VecCopy(&tmp, (MTH_tt_Vector3*)((char*)ev + 4));
        } else if (t > 1.0f) {
            MTH_M_VecCopy(&tmp, (MTH_tt_Vector3*)(rec + 4));
        } else {
            register float* e = (float*)((char*)ev + 4);
            register float* r = (float*)(rec + 4);
            register MTH_tt_Vector3* d = &tmp;
            register float omt = 1.0f - t;
            register float tt = t;
            asm {
                psq_l f3, 0(e), 0, 0
                lfs f2, 8(e)
                psq_l f4, 0(r), 0, 0
                ps_muls0 f5, f3, omt
                lfs f3, 8(r)
                fmuls f0, f2, omt
                ps_madds0 f2, f4, tt, f5
                psq_st f2, 0(d), 0, 0
                fmadds f0, f3, tt, f0
                stfs f0, 8(d)
            }
        }
        if (p->c0c != 0) {
            ((EVE_tt_ModVirt*)p->c0c)->f37(tr->u14, &tmp);
        } else {
            fn_8006E2D8(lbl_8054DD84, tr->u14, &tmp);
        }
    } else {
        unsigned long col;
        if (ev->flags2 & 0x10) {
            col = *(unsigned long*)((char*)ev + 4);
        } else {
            col = ABGR_u32_Interpol2Colors(*(unsigned long*)((char*)ev + 4), *(unsigned long*)(rec + 4), t);
        }
        if (p->c0c != 0) {
            ((EVE_tt_ModVirt*)p->c0c)->f35(tr->u14, col);
        } else {
            fn_8006E1B8(lbl_8054DD84, tr->u14, col);
        }
    }
}

// ---- 0x80193658 ----
// NONMATCHING: 94% list append: store order and realloc/branch layout differ
extern "C" void fn_80193658(EVE_tt_ListTracks* lt, unsigned long key, unsigned short a, unsigned short b) {
    if (lt != 0) {
        if (lt->arr1c == 0) {
            lt->arr1c = (EVE_tt_Pair*)fn_8001CBD8(lbl_804A807C, 0x28);
            lt->count20 = 0;
        } else {
            unsigned long n = lt->count20;
            if (n % 5 == 0) {
                lt->arr1c = (EVE_tt_Pair*)fn_800404E8(lbl_804A807C, lt->arr1c, (n + 5) * 8);
            }
        }
        lt->arr1c[lt->count20].p4 = (void*)key;
        lt->arr1c[lt->count20].k2 = a;
        ((unsigned short*)lt->arr1c)[lt->count20 * 4] = b;
        lt->count20 = lt->count20 + 1;
    }
}

// ---- 0x80193734 ----
// NONMATCHING: 98% list remove: copy order and tail branch layout differ
extern "C" void fn_80193734(EVE_tt_ListTracks* lt, unsigned long key) {
    if (lt == 0) return;
    if (lt->arr1c == 0) return;
    for (unsigned long i = 0; i < lt->count20; i++) {
        if ((unsigned long)lt->arr1c[i].p4 == key) {
            if (i != lt->count20 - 1) {
                lt->arr1c[i].p4 = lt->arr1c[lt->count20 - 1].p4;
                lt->arr1c[i].k0 = lt->arr1c[lt->count20 - 1].k0;
                lt->arr1c[i].k2 = lt->arr1c[lt->count20 - 1].k2;
            }
            lt->count20--;
            i--;
        }
    }
    if (lt->count20 == 0) {
        fn_800403C4(lbl_804A807C, lt->arr1c);
        lt->arr1c = 0;
    } else {
        if (lt->count20 % 5 == 0) {
            lt->arr1c = (EVE_tt_Pair*)fn_800404E8(lbl_804A807C, lt->arr1c, lt->count20 * 8);
        }
    }
}

// ---- 0x80193858 ----
// NONMATCHING: 93% reference change: register order of the track loop differs
void EVE::ChangeReferenceTrl(EVE_tt_ListParams* lp, EVE_tt_ListTracks* lt, OBJ* old, OBJ* nw) {
    if (lp != 0) {
        if (lp->obj0 == old) lp->obj0 = nw;
        for (unsigned long i = 0; i < lp->count8; i++) {
            if (lp->params[i].o08 == old) lp->params[i].o08 = nw;
        }
    }
    if (lt == 0) return;
    if (!(lt->flags8 & 8) && !(lt->flags8 & 0x10) && lt->p28 != 0) {
        for (unsigned long i = 0; i < lt->p28->count; i++) {
            if (((OBJ**)lt->p28->items)[i] == old) ((OBJ**)lt->p28->items)[i] = nw;
        }
    }
    for (unsigned long i = 0; i < lt->count4; i++) {
        unsigned short k;
        EVE_tt_Track* tr = &lt->tracks[i];
        for (k = 0; k < tr->count8; k++) {
            EVE_tt_Item* it = fn_80196688(tr, k);
            unsigned short fl = (tr->u18 & 0x80000000) ? tr->u1c : it->flags2;
            if (fl & 2) continue;
            if ((int)tr->kindC == 0x14) {
                if (it->p4 == old) it->p4 = nw;
            } else if ((int)tr->kindC == 0xc) {
                unsigned short v = ((unsigned short*)it)[2];
                if (v == 2 && it->p8 != 0 && it->p8->o4 != 0) continue;
                if (v == 1 && (fl & 0x80a0) != 0) {
                    EVE_tt_RefNode* q = it->p8->p20;
                    if (q != 0 && q->o4 == (unsigned long)old) q->o4 = (unsigned long)nw;
                }
            } else if ((int)tr->kindC == 1) {
                if (it->p4 != 0) SCR::ChangeReferenceNodes((unsigned long*)((char*)it->p4 + 4), old, nw);
            }
        }
    }
}

// ---- 0x80193A64 ----
void EVE::DestroyContentTrl(EVE_tt_ListTracks* lt) {
    if (lt->count4 != 0) {
        for (unsigned long i = 0; i < lt->count4; i++) {
            DestroyTrackTrl(&lt->tracks[i], lt);
        }
        fn_800403C4(lbl_804A807C, lt->tracks);
    }
    lt->count4 = 0;
    lt->tracks = 0;
    if (lt->flags8 & 2) RemoveListSignalTracks(lt);
    if (lt->p24 != 0) {
        fn_800403C4(lbl_804A807C, lt->p24);
        lt->p24 = 0;
    }
    DestroySpecificContentTrl(lt);
}

// ---- 0x80193B24 ----
void EVE::DestroySpecificContentTrl(EVE_tt_ListTracks* lt) {
    unsigned long f = lt->flags8;
    if (!(f & 0x20)) return;
    if (f & 0x18) return;
    DestroySpecificContentTrl_Cinematic(lt);
}

// ---- 0x80193B48 ----
void EVE::DestroySpecificContentTrl_Cinematic(EVE_tt_ListTracks* lt) {
    EVE_tt_ObjArray* arr = lt->p28;
    if (arr != 0) {
        arr->count = 0;
        fn_800403C4(lbl_804A807C, arr->items);
        arr->items = 0;
        fn_800403C4(lbl_804A807C, lt->p28);
        lt->p28 = 0;
    }
}

// ---- 0x80193BA8 ----
extern "C" void fn_80193BB0(EVE_tt_ListTracks* lt, long keep);
extern "C" void fn_80193BA8(EVE_tt_ListTracks* lt) { fn_80193BB0(lt, 0); }

// ---- 0x80193BB0 ----
extern "C" void fn_80193BB0(EVE_tt_ListTracks* lt, long keep) {
    if (lt == 0) return;
    if (keep == 0) {
        if (fn_80031E0C() == 0) return;
    }
    if (lt->arr1c != 0) {
        for (unsigned long i = 0; i < lt->count20; i++) {
            EVE_tt_Pair* e = &lt->arr1c[i];
            if (e->k0 == 0) fn_80087AA4(e->p4, lt);
        }
        fn_800403C4(lbl_804A807C, lt->arr1c);
        lt->arr1c = 0;
    }
    EVE::DestroyContentTrl(lt);
    if (keep == 0) fn_800403C4(lbl_804A807C, lt);
}

// ---- 0x80193C7C ----
extern "C" void fn_80193C7C(EVE_tt_Track* tr) {
    tr->p04 = 0;
    if ((int)tr->kindC == 0x15) {
        void* m = fn_8001CBD8(lbl_804A807C, 0xe8);
        memset(m, 0, 0xe8);
        tr->p04 = m;
    }
}

// ---- 0x80193CDC ----
// NONMATCHING: 96% param-sub alloc: bne/b branch layout differs
extern "C" void fn_80193CDC(EVE_tt_ParamSub* s, EVE_tt_ListTracks* lt, long unused, void* a) {
    s->count8 = 0;
    s->params = 0;
    s->u4 = 2;
    s->p1c = a;
    if (lt != 0) {
        unsigned long n = lt->count4;
        if (n != 0) {
            s->count8 = n;
            s->params = (EVE_tt_Param*)fn_8001CBD8(lbl_804A807C, n * 0x1c);
            memset(s->params, 0, s->count8 * 0x1c);
        }
    }
}

// ---- 0x80193D5C ----
extern "C" void fn_80193E28(EVE_tt_ListTracks* lt, EVE_tt_Param* p, EVE_tt_Track* tr);
extern "C" void fn_80193D5C(EVE_tt_ParamSub* s, EVE_tt_ListTracks* lt, long unused) {
    if (s->count8 != 0) {
        for (unsigned long i = 0; i < s->count8; i++) {
            if (lt != 0 && lt->count4 > i) {
                fn_80193E28(lt, &s->params[i], &lt->tracks[i]);
            } else {
                fn_80193E28(lt, &s->params[i], 0);
            }
        }
        fn_800403C4(lbl_804A807C, s->params);
    }
    s->u0 = 0;
    s->u4 = 0;
    s->count8 = 0;
    s->params = 0;
    s->p1c = 0;
}

// ---- 0x80193E28 ----
extern "C" void fn_80193E28(EVE_tt_ListTracks* lt, EVE_tt_Param* p, EVE_tt_Track* tr) {
    if (p->u6 & 8) {
        if (tr != 0 && ((int)tr->kindC == 0x13 || (int)tr->kindC == 0x11)) {
            EVE::AnimationEvent_DestroyPlayer(lt, p, tr);
        }
        fn_800403C4(lbl_804A807C, p->p14);
        p->p14 = 0;
        p->u6 = (unsigned short)(p->u6 & ~8);
    }
}

// ---- 0x80193EAC ----
void EVE::CreateExtendedParam(EVE_tt_Param* p) {
    if (!(p->u6 & 8)) {
        p->p14 = fn_8001CBD8(lbl_804A807C, 0x28);
        memset(p->p14, 0, 0x28);
        p->u6 = (unsigned short)(p->u6 | 8);
    }
}

// ---- 0x80193F10 ----
// NONMATCHING: 96% object/param resolve: the target recomputes o+0x2c per call (ours keeps it in r30 and lp in r26) and tests o != 0 once more
struct EVE_ObjMod { char pad[0x2c]; char tbl; };
inline char* EVE_ObjModTbl(OBJ* o) { return &((EVE_ObjMod*)o)->tbl; }
extern "C" void fn_80193F10(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p) {
    OBJ* o = lp->obj0;
    if (lp->p1c != 0) {
        if (lp->p1c->po_GetObjById(tr->u1e) != 0) {
            o = lp->p1c->po_GetObjById(tr->u1e);
        }
    }
    SKL* m1 = 0;
    char* m2 = 0;
    if (o != 0) {
        m1 = (SKL*)fn_80076DE4(lbl_8054DD84, EVE_ObjModTbl(o), 6, tr->b0f);
    }
    if (o != 0) {
        m2 = fn_80076DE4(lbl_8054DD84, EVE_ObjModTbl(o), 4, 0);
    }
    unsigned char c = tr->chanE;
    if (c != 0xff) {
        if (m1 != 0) {
            if ((int)c >= (int)*(unsigned short*)((char*)m1 + 0x4c)) {
                o = 0;
            } else {
                o = ((OBJ**)*(char**)((char*)m1 + 0x50))[c];
            }
        } else if (c == 0) {
            o = lp->obj0;
        } else if (m2 != 0) {
            unsigned long stride = *(unsigned long*)(m2 + 0x28);
            char* base = *(char**)(m2 + 0x24);
            o = *(OBJ**)(base + (c - 1) * stride);
        } else {
            o = 0;
        }
    }
    p->o08 = o;
    p->c0c = 0;
    unsigned long rank;
    if (m1 != 0) {
        rank = m1->u32_GetBoneRank(o);
    } else {
        rank = (unsigned long)-1;
    }
    p->rank10 = rank;
    if (o != 0) {
        unsigned long f = tr->u10;
        if (f & 1) {
            unsigned short flA = tr->flagsA;
            unsigned short type = (unsigned short)((f & 0xffff0000) >> 17);
            unsigned short idx = (unsigned short)((f & 0xffff) >> 1);
            if (flA & 0x20) {
                if (flA & 0x40) {
                    p->c0c = lbl_8054DD84->po_ModifierFindByWorldID(type, idx);
                } else {
                    p->c0c = lbl_8054DD84->po_ModifierFindByID((TOOarray*)EVE_ObjModTbl(o), type, idx);
                }
            } else {
                if (flA & 0x40) {
                    char* r7 = *(char**)((char*)lbl_8054DD84 + 0xc);
                    if (r7 != 0) {
                        p->c0c = fn_80076DE4(lbl_8054DD84, r7 + 0x18, type, idx);
                    } else {
                        p->c0c = 0;
                    }
                } else {
                    p->c0c = fn_80076DE4(lbl_8054DD84, EVE_ObjModTbl(o), type, idx);
                }
            }
        }
    }
}

// ---- 0x80194104 ----
void EVE::GetRankObjTrl(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, OBJ* o, unsigned long& a, unsigned long& b, unsigned long& c) {
    c = (unsigned long)-1;
    b = (unsigned long)-1;
    a = (unsigned long)-1;
    unsigned long i;
    unsigned long cnt = 0;
    for (i = 0; i < lt->count4; i++) {
        if (lp->params[i].o08 == o) {
            unsigned long k = cnt;
            cnt++;
            switch (k) {
            case 0:
                a = i;
                break;
            case 1:
                b = i;
                break;
            case 2:
                c = i;
                return;
            }
        }
    }
}

// ---- 0x8019418C ----
void EVE::GetRankChannelTrl(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned short ch, unsigned long& a, unsigned long& b, unsigned long& c) {
    c = (unsigned long)-1;
    b = (unsigned long)-1;
    a = (unsigned long)-1;
    unsigned long i;
    unsigned long cnt = 0;
    for (i = 0; i < lt->count4; i++) {
        if ((int)ch == (int)lt->tracks[i].chanE) {
            unsigned long k = cnt;
            cnt++;
            switch (k) {
            case 0:
                a = i;
                break;
            case 1:
                b = i;
                break;
            case 2:
                c = i;
                return;
            }
        }
    }
}

// ---- 0x80194218 ----
// The packet symbol SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl names 4 arguments, but the
// body takes 5 (r3..r7: lt, lp, a (Track*), b (Param*), idx). It is kept as extern "C" under the packet symbol so
// the address and callers stay the same.
extern "C" void SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* a, EVE_tt_Param* b, unsigned long idx) {
    EVE_tt_Param tmpP;
    EVE_tt_Track tmpT;
    memcpy(&tmpT, a, 0x20);
    memcpy(&tmpP, b, 0x1c);
    memcpy(a, &lt->tracks[idx], 0x20);
    memcpy(b, &lp->params[idx], 0x1c);
    memcpy(&lt->tracks[idx], &tmpT, 0x20);
    memcpy(&lp->params[idx], &tmpP, 0x1c);
}

// ---- 0x801942C8 ----
// NONMATCHING: 91% rank pass: register order and branch layout differ
// Rank fix-up pass over one ListParams/ListTracks pair (argument order as in the asm: lp first, lt second).
extern "C" void fn_801942C8(EVE_tt_ListParams* lp, EVE_tt_ListTracks* lt) {
    int r26;
    do {
        unsigned long A, B, C;
        EVE::GetRankChannelTrl(lt, lp, 0, A, B, C);
        if (A != 0 && A != (unsigned long)-1) {
            SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl(lt, lp, &lt->tracks[0], &lp->params[0], A);
            r26 = 1;
        } else if (B != 1 && B != (unsigned long)-1) {
            SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl(lt, lp, &lt->tracks[1], &lp->params[1], B);
            r26 = 1;
        } else if (C != 2 && C != (unsigned long)-1) {
            SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl(lt, lp, &lt->tracks[2], &lp->params[2], C);
            r26 = 1;
        } else {
            r26 = 0;
            for (unsigned long i = 0; i < lt->count4; i++) {
                EVE_tt_Param* P = &lp->params[i];
                EVE_tt_Track* T = &lt->tracks[i];
                if (P->o08 == 0) continue;
                void* X = *(void**)((char*)P->o08 + 8);
                if (X == 0) continue;
                OBJ* o = X ? *(OBJ**)X : 0;
                EVE::GetRankObjTrl(lt, lp, o, A, B, C);
                if (A == (unsigned long)-1) continue;
                if (A > i) {
                    SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl(lt, lp, T, P, A);
                    i--;
                    r26 = 1;
                    continue;
                }
                if (B != (unsigned long)-1 && B > i) {
                    SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl(lt, lp, T, P, B);
                    i--;
                    r26 = 1;
                    continue;
                }
                if (C != (unsigned long)-1 && C > i) {
                    SwapTrlParams__3EVEFP17EVE_tt_ListTracksP17EVE_tt_ListParamsUlUl(lt, lp, T, P, C);
                    r26 = 1;
                    i--;
                }
            }
        }
    } while (r26 != 0);
}

// ---- 0x801944E0 ----
// NONMATCHING: 98% init and track loop: register order differs
extern "C" void fn_801944E0(OBJ* a, EVE_tt_ListParams* lp, EVE_tt_ListTracks* lt, long flag) {
    lp->obj0 = a;
    lp->u4 = 2;
    EVE_tt_Param* par = lp->params;
    EVE_tt_Track* tr = lt->tracks;
    unsigned long i = 0;
    for (i = 0; i < lt->count4; i++) {
        fn_801972F8(lt, tr, par);
        fn_80193F10(lt, lp, tr, par);
        tr++;
        par++;
    }
    if (flag != 0) fn_801942C8(lp, lt);
}

// ---- 0x8019457C ----
// Per-kind loader dispatch: each case calls its loader once per item of the track (u16 index), threading the write pointer.
unsigned long* EVE::pu32_LoadEventTrl(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned long* pu) {
    unsigned short tmp = 0;
    unsigned short i;
    switch (tr->kindC) {
    case 14:
        i = 0;
        while (i < tr->count8) {
            pu = fn_801B0634(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 15:
        i = 0;
        while (i < tr->count8) {
            pu = fn_8018A964(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 16:
        i = 0;
        while (i < tr->count8) {
            pu = EVE::AnimSnapEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 1:
        i = 0;
        while (i < tr->count8) {
            pu = fn_80190D94(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 2:
        i = 0;
        while (i < tr->count8) {
            pu = fn_801930C4(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 3:
        i = 0;
        while (i < tr->count8) {
            pu = fn_8018FA44(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 4:
        i = 0;
        while (i < tr->count8) {
            pu = fn_8019080C(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 12:
        i = 0;
        while (pu != 0 && i < tr->count8) {
            pu = EVE::CameraEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 5:
        i = 0;
        while (i < tr->count8) {
            pu = EVE::MorphingEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 10:
        i = 0;
        while (i < tr->count8) {
            pu = fn_801911C8(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 11:
        i = 0;
        while (i < tr->count8) {
            pu = EVE::CommentEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 7:
    case 8:
    case 9:
        i = 0;
        while (i < tr->count8) {
            pu = EVE::ValueEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 13:
        i = 0;
        while (pu != 0 && i < tr->count8) {
            pu = EVE::ActionEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 17:
    case 19:
        i = 0;
        while (i < tr->count8) {
            pu = fn_80191F68(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 20:
        i = 0;
        while (i < tr->count8) {
            pu = EVE::SnapEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 21:
        i = 0;
        while (i < tr->count8) {
            pu = EVE::DialogEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    case 22:
        i = 0;
        while (i < tr->count8) {
            pu = EVE::AFXEvent_pu32_Load(lt, tr, i, pu, &tmp);
            i++;
        }
        break;
    default:
        break;
    }
    return pu;
}

// ---- 0x801949E0 ----
// NONMATCHING: 95% dialog-track dispatch: register order differs
unsigned long* EVE::pu32_LoadTrlSpecific(EVE_tt_Track* tr, unsigned long* pu) {
    if (tr->kindC == 0x15) {
        pu = DialogTrack_pu32_Load(tr, pu);
    }
    return pu;
}

// ---- 0x80194A14 ----
// NONMATCHING: 96% LoadTrl: register allocation of var27 and a few branch layouts differ
// Dialect-independent helpers used by LoadTrl (stream readers, heap, error log).
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, long kind, long a, long b);
extern "C" unsigned short fn_8002CC1C(unsigned long** cur, long kind, long flags);
extern "C" unsigned char fn_8002C964(unsigned long** cur, long kind, long flags);
extern "C" void fn_8002D720(void* dst, unsigned long** cur, long size, long kind, long flags);
extern "C" void fn_8002DD9C(void* dst, unsigned long** cur, long kind, long flags);
extern "C" void fn_80083024(const char* a, const char* b, ...);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, long kind, void* user);
void Priv_ReadDOEf32(float* f, void** cur, unsigned char n, const char* s);
void Priv_ReadDOEu16(unsigned short* f, void** cur, unsigned char n, const char* s);
void Priv_ReadDOEu8(unsigned char* f, void** cur, unsigned char n, const char* s);
extern char lbl_80428380[];
extern unsigned long lbl_8054DFA0;
extern float lbl_8054F060;

void EVE::LoadTrl(EVE_tt_ListTracks* lt, unsigned long* pu) {
    unsigned long var27;
    unsigned long* sp8 = pu;
    EVE_tt_ObjArray sp10;
    unsigned long n = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
    if (n + 0x10000 == 0xffffffff) {
        var27 = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
        lt->count4 = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
    } else {
        var27 = 0;
        lt->count4 = n;
    }
    if (var27 > 0x19) {
        fn_80083024(lbl_80428380, 0, var27, 0x19);
        lt->u14 = 0xffffffff;
        return;
    }
    lt->u14 = var27;
    unsigned long fl = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0) & 0xfffffffe;
    lt->flags8 = fl;
    if ((fl & 0x10) != 0 && (fl & 8) != 0) lt->flags8 = fl & 0xfffffff7;
    if (var27 >= 4) {
        *((unsigned char*)lt + 0xc) = fn_8002C964((unsigned long**)&sp8, 2, 0);
    } else {
        *((unsigned char*)lt + 0xc) = 0x3c;
    }
    if (var27 >= 0x12) fn_8002DD9C(0, (unsigned long**)&sp8, 1, 0);
    if (var27 >= 0xf) fn_8002DD9C(0, (unsigned long**)&sp8, 1, 0);
    if (var27 >= 0x11) {
        fn_8002D720(0, (unsigned long**)&sp8, 0x40, 1, 0);
        unsigned long cnt = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
        for (unsigned long k = 0; k < cnt; k++) {
            fn_8002DD9C(0, (unsigned long**)&sp8, 1, 0);
            fn_8002DD9C(0, (unsigned long**)&sp8, 1, 0);
            Priv_ReadDOEf32(0, (void**)&sp8, 1, 0);
        }
    }
    sp10.count = 0;
    sp10.items = 0;
    if (var27 == 0x15) {
        unsigned long cnt = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
        for (unsigned long k = 0; k < cnt; k++) {
            sp10.u16_AddAndGetObjId((OBJ*)fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0), 1);
            fn_8002D720(0, (unsigned long**)&sp8, 0x40, 3, 0);
        }
    }
    unsigned long var26_3 = 0;
    if (lt->count4 != 0) {
        lt->tracks = (EVE_tt_Track*)fn_800400DC(lbl_804A807C, lt->count4 << 5, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        unsigned long var29 = 0;
        while (var29 < lt->count4) {
            EVE_tt_Track* tr = &lt->tracks[var29];
            if (var27 >= 0x11) {
                fn_8002DD9C(0, (unsigned long**)&sp8, 3, 0);
                Priv_ReadDOEf32(0, (void**)&sp8, 3, 0);
            }
            unsigned short var25 = 0;
            if (var27 < 0x19) {
                unsigned short t3 = (unsigned short)fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
                tr->u1e = t3;
                var25 = t3;
            } else {
                tr->u1e = fn_8002CC1C((unsigned long**)&sp8, 2, 0);
            }
            if (var27 < 0x15) {
                tr->u1e = sp10.u16_AddAndGetObjId((OBJ*)(unsigned long)var25, 1);
            }
            if (var27 >= 0x13) {
                if (var27 < 0x19) {
                    fn_8002CC1C((unsigned long**)&sp8, 2, 0);
                } else {
                    Priv_ReadDOEu16(0, (void**)&sp8, 3, 0);
                }
            }
            tr->count8 = fn_8002CC1C((unsigned long**)&sp8, 2, 0);
            unsigned char var25_2 = 0;
            if (var27 >= 0x10) {
                if (var27 < 0x19) {
                    tr->kindC = fn_8002C964((unsigned long**)&sp8, 2, 0);
                    var25_2 = fn_8002C964((unsigned long**)&sp8, 2, 0);
                } else {
                    tr->kindC = fn_8002C964((unsigned long**)&sp8, 2, 0);
                }
            } else {
                tr->kindC = fn_8002CC1C((unsigned long**)&sp8, 2, 0);
            }
            tr->flagsA = fn_8002CC1C((unsigned long**)&sp8, 2, 0);
            if (var27 <= 0x16) tr->flagsA = (unsigned short)(tr->flagsA & 0xffdf);
            if (var25_2 & 1) tr->flagsA = (unsigned short)(tr->flagsA | 0x80);
            tr->chanE = fn_8002C964((unsigned long**)&sp8, 2, 0);
            tr->b0f = fn_8002C964((unsigned long**)&sp8, 2, 0);
            tr->u10 = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
            tr->u14 = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
            tr->u18 = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
            if (var27 < 0x11) tr->u18 = (unsigned short)tr->u18;
            tr->items = 0;
            tr->p04 = 0;
            if (tr->count8 != 0) {
                if ((lt->flags8 & 8) != 0 && lt->u14 >= 0xd) {
                    if (tr->kindC == 1) {
                        lt->count4 = var29;
                        EVE::DestroyContentTrl(lt);
                        lt->flags8 = lt->flags8 | 0x80;
                        return;
                    }
                    long sz = fn_80196A5C(tr);
                    if (sz == 0) {
                        lt->tracks = 0;
                        lt->flags8 = lt->flags8 | 0x80;
                        return;
                    }
                    unsigned long tot = (unsigned long)(sz * tr->count8);
                    unsigned long extra = 0;
                    if ((tr->u18 & 0x20000) != 0) {
                        unsigned long c = tr->count8 - 1;
                        switch (tr->kindC) {
                        case 2:
                            if ((tr->u18 & 0x04000000) != 0) extra = c * 6; else extra = c * 0xc;
                            break;
                        case 3:
                            if ((tr->u18 & 0x08000000) != 0) extra = c * 8;
                            else if ((tr->u18 & 0x04000000) != 0) extra = c * 6;
                            else if ((tr->u18 & 0x02000000) != 0) extra = c * 4;
                            else extra = c * 0x10;
                            break;
                        case 4:
                            if ((tr->u18 & 0x02000000) != 0) extra = c * 6;
                            else if ((tr->u18 & 0x04000000) != 0) extra = c * 0xc;
                            else if ((tr->u18 & 0x08000000) != 0) extra = c * 0x12;
                            else extra = c * 0x24;
                            break;
                        }
                    }
                    tr->items = (char*)fn_800400DC(lbl_804A807C, tot, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
                    memset(tr->items, 0, tot);
                    if ((tr->u18 & 0x20000) != 0 && extra != 0) {
                        tr->p04 = fn_800400DC(lbl_804A807C, extra, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
                        memset(tr->p04, 0, extra);
                    }
                    lbl_8054DFA0 += tot + extra;
                } else {
                    unsigned char kk = tr->kindC;
                    if (kk == 0x10 || kk == 0x14 || kk == 0x16) lt->flags8 = lt->flags8 | 0x100;
                    unsigned long tot = (unsigned long)(tr->count8 * fn_80196A5C(tr));
                    if (tot == 0) {
                        lt->tracks = 0;
                        lt->flags8 = lt->flags8 | 0x80;
                        return;
                    }
                    tr->items = (char*)fn_800400DC(lbl_804A807C, tot, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
                    memset(tr->items, 0, tot);
                    lbl_8054DFA0 += tot;
                }
                sp8 = EVE::pu32_LoadEventTrl(lt, tr, sp8);
                if (sp8 == 0) {
                    lt->u14 = 0xffffffff;
                    return;
                }
            }
            sp8 = EVE::pu32_LoadTrlSpecific(tr, sp8);
            Priv_ReadDOEu16(0, (void**)&sp8, 3, 0);
            Priv_ReadDOEu8(0, (void**)&sp8, 3, 0);
            Priv_ReadDOEu8(0, (void**)&sp8, 3, 0);
            fn_8002D720(0, (unsigned long**)&sp8, 0x18, 3, 0);
            if (var27 >= 3) fn_8002DD9C(0, (unsigned long**)&sp8, 3, 0);
            if ((lt->flags8 & 8) != 0 && tr->kindC == 0x10) {
                fn_800403C4(lbl_804A807C, tr->items);
                var29 -= 1;
                var26_3 = 1;
                lt->count4 = lt->count4 - 1;
            }
            var29++;
        }
    }
    if (var26_3 != 0) {
        lt->tracks = (EVE_tt_Track*)fn_800404E8(lbl_804A807C, lt->tracks, lt->count4 << 5);
    }
    if ((lt->flags8 & 2) != 0) {
        EVE_tt_ListSignalTracks* sl = (EVE_tt_ListSignalTracks*)fn_800400DC(lbl_804A807C, 0xc, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        lt->sig10 = sl;
        sp8 = EVE::pu32_LoadListSignalTracks(sp8, *sl);
    } else {
        lt->sig10 = 0;
    }
    *(float*)((char*)lt + 0x18) = lbl_8054F060;
    lt->p24 = 0;
    if (var27 >= 0x14) {
        Priv_ReadDOEu16(0, (void**)&sp8, 1, 0);
        unsigned long t7 = fn_8002CCDC((unsigned long**)&sp8, 2, 0, 0);
        if (t7 != 0) {
            lt->p24 = fn_800401B0(lbl_804A807C, t7, 0x10, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        }
        fn_8002D720(lt->p24, (unsigned long**)&sp8, t7, 2, 0);
    }
    sp8 = EVE::pu32_LoadSpecific(lt, sp8);
    if ((lt->flags8 & 8) == 0 && (lt->flags8 & 0x10) == 0 && sp10.count != 0) {
        EVE::SetSpecific(lt);
        lt->p28 = (EVE_tt_ObjArray*)fn_800400DC(lbl_804A807C, 8, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        memcpy(lt->p28, &sp10, 8);
        return;
    }
    sp10.EmptyContent();
}

// ---- 0x801953DC ----
unsigned short EVE_tt_ObjArray::u16_AddAndGetObjId(OBJ* o, unsigned long n) {
    if (n == 0) {
        if (o == 0 || (unsigned long)o == 0xffff) return (unsigned short)(0x10000 - 1);
        for (unsigned long i = 0; i < count; i++) {
            if (((OBJ**)items)[i] == o) return (unsigned short)i;
        }
    }
    count = count + 1;
    items = fn_800404E8(lbl_804A807C, items, count * 4);
    ((OBJ**)items)[count - 1] = o;
    return (unsigned short)((unsigned short)count - 1);
}
