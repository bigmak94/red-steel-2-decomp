// SNF (sound/occluder zones, the "SNF" manager) 0x8017ADF0-0x8017C1E4: frame update, occluder and global
// registration, zone settings. Part of the BVO TU (BVO_8017C1E4.cpp holds the WOL code that follows).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];             // engine heap
extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_80040290(void*, unsigned long);
extern "C" void fn_80040488(void*, void*);

struct SNF;
struct SLib_instance;
struct MTH_tt_Curve;
struct ZON_tt_Area;
struct MTH_tt_Box;
struct SNF_tt_GlobalRaycast { struct { SNF* x0; float x4; unsigned short x8; unsigned short xa; } s[2]; };   // 0x18
struct K3D_geometric { unsigned long GMatID(unsigned long, unsigned long, unsigned long); };
struct MTH_tt_TrMatrix;
struct ViD_tt_RayCast { char pad_00[8]; float dist; char pad_0c[0x30 - 0x0c]; unsigned long x30; unsigned long x34; char pad_38[0x5c - 0x38]; };   // 0x5C bytes
struct SNFProxEntry { SNF* s; float dist; unsigned short flag; unsigned short matid; };   // 0x0c
struct SNFProxPair { SNFProxEntry e[2]; };

// zone manager: pt_GetArea / pt_GetBind are its members, the zone object is SNF+0x24
struct ZON_Zon {
    char pad_0000[0x30];
    K3D_geometric* x30;
    ZON_tt_Area* pt_GetArea(unsigned long, unsigned long);
    void* pt_GetBind(unsigned long, unsigned long);
};
struct SLib_instance {
    char pad_0000[0x78];
    unsigned long x78;
    unsigned long x7c;
    char pad_0080[0x1e0 - 0x80];
    unsigned short x1e0;
    void SetChannelVolume(unsigned long, long);
};
struct ZON_ASlot_SNDFxBind {
    char pad_00[4];
    unsigned long x04;
    unsigned long x08;
    unsigned long x0c;
    char pad_10[8];
    MTH_tt_Curve* x18;
    MTH_tt_Curve* x1c;
    MTH_tt_Curve* x20;
    MTH_tt_Curve* x24;
    MTH_tt_Curve* x28;
    MTH_tt_Curve* x2c;
    MTH_tt_Curve* x30;

    // nested bind-tree node (0x30 bytes): 0x24 bytes of MTH_tt_Box, two child nodes, a u16 table
    struct OK3 {
        char box_[0x24];
        OK3* kid[2];
        unsigned short* x2c;
        OK3();
        ~OK3();
        OK3* po_Duplicate();
        unsigned char* pu8_LoadFromBuffer(unsigned char* src);
        static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    };
};

// pool object (lbl_804B2A64 / lbl_804B2AAC): items pointer, stride, count at +0xC
struct SNFPool {
    void* items;
    unsigned long stride;
    unsigned long x08;
    unsigned long count;
};

extern SNFPool lbl_804B2AAC;                 // occluder entries (element stride from +4, obj at +4, refcount at +0x10)
extern SNFPool lbl_804B2A64;                 // global SNF list (SNF* at element +0)
extern SNFProxEntry lbl_804B2A28[5];         // per-slot proximity results (2 slots x 2 entries)
extern char lbl_804B2A84[0x28];              // occluder registration pool
extern char lbl_804A807C[0x480];             // engine heap
extern char* lbl_8054E004;              // universe-like object (sound tuner table at +0xA34 / +0xA38)
extern OBJ* lbl_8054DD84;
extern unsigned long lbl_8054D180;           // tuner value 1 (clamped 50..20000)
extern unsigned long lbl_8054D184;           // tuner value 2
extern char lbl_8042805C[];
extern char lbl_80428090[];                  // "[SNF]ERR1000: Bad bind slot type" (Assert text)                  // "[SNF]ERR1006: Global SNF is not enabled on WORLD" (Assert text)
extern void* lbl_8054DE88[2];           // per-slot SNF object pointers (8 bytes, small data)

extern "C" void* fn_80040290(void*, unsigned long);
extern "C" void fn_80040488(void*, void*);
extern "C" void fn_800258C0(void*, unsigned long, unsigned long, long);
extern "C" void fn_80025094(void*, unsigned long, unsigned long, long);
extern "C" void fn_80025230(void*, void*);
extern "C" unsigned long fn_80025638(void*, void*);
extern "C" void fn_80025548(void*, unsigned long);
extern "C" void fn_80025B18(void*, void*, void*);
extern "C" void fn_80025C5C(void*, void*);
extern "C" long fn_80025A9C(void*, void*, long);
extern "C" void fn_80025170(void*);
extern "C" void fn_80176A24(void*, void*);
extern "C" void* fn_801D2F8C(void*, long);
extern "C" void* fn_801D3080(void*, long);
extern "C" void fn_8001594C(MTH_tt_Vector3*);
extern "C" long fn_8012878C(void*, SNF_tt_GlobalRaycast*);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* fn_80128430(void*);
extern "C" unsigned short fn_8002CC1C(unsigned char**, long, long);
void MTH_SetDefaultBox(MTH_tt_Box*);
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box*, unsigned char*);
extern "C" void* __ct__Q219ZON_ASlot_SNDFxBind3OK3Fv(void*);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3*, const MTH_tt_TrMatrix*, const MTH_tt_Vector3*);
void MTH_Vec3Add(MTH_tt_Vector3*, const MTH_tt_Vector3*, const MTH_tt_Vector3*);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void fn_8017AF38(unsigned long);
extern "C" unsigned long fn_8017AF4C();
extern "C" void fn_8017AF54(unsigned long);
extern "C" unsigned long fn_8017AF5C();
template <class T> void SLib_Clamp(T&, T, T);

// per-slot zone state of an SNF (2 slots, 0x90 bytes each, starting at SNF+0x30)
struct SNF_Slot {
    char pad_00[8];
    float fade;                 // 0x08
    SLib_instance* ch[2];       // 0x0c
    void* area[2];              // 0x14
    unsigned short kind;        // 0x1c
    unsigned short id;          // 0x1e
    void* x20;                  // 0x20
    void* bind;                 // 0x24
    char pad_28[4];
    float x2c;                  // 0x2c
    long vol[2];                // 0x30
    unsigned long lim[2];       // 0x38
    long pan[2][4];             // 0x40
    MTH_tt_Vector3 pos[2];      // 0x60
    char pad_78[0x90 - 0x78];
};

struct SNF {
    char pad_0000[0x04];
    unsigned long x04;
    char pad_0008[0x18];
    unsigned long x20;
    ZON_Zon* x24;
    void* x28;
    float x2c;
    SNF_Slot slot[2];           // 0x30
    char pad_0150[0x1b4 - 0x150];
    float x1b4;
    unsigned long x1b8;

    static void OneFrame();
    static void Occluder_OneFrame();
    void Occluder_RegisterMe() const;
    void Occluder_UnregisterMe() const;
    static void InitStaticContents();
    static long Occluder_i_TunerCallback(unsigned long, void*);
    static unsigned long Occluder_u_GetFrequencyFromGlobalPosition(const SLib_instance*);
    void Global_RegisterMe() const;
    void Global_UnregisterMe() const;
    void CalcActivatorPosition();
    void Prepare();
    void ComputeBuffer_Alloc();
    void GlobalToLocal(MTH_tt_Vector3*, MTH_tt_Vector3*);
    void LocalToGlobal(MTH_tt_Vector3*, MTH_tt_Vector3*);
    long b_CalcProximityTestPoint(ZON_ASlot_SNDFxBind*, MTH_tt_Vector3*, MTH_tt_Vector3*);
    long b_GeometryHitTest(MTH_tt_Vector3*, ViD_tt_RayCast*);
    void Assert(unsigned long, const char*, ...) const;
    static void Global_OneFrame();
    void ClearCurrentResult(unsigned long);
    void ApplyCurrZoneSettings(unsigned long);
    static unsigned long Global_u_GetActiveList(SNF**);
    static void Global_UpdateZoneId(SNF**, unsigned long, SNF_tt_GlobalRaycast*);
    static void Global_GetProximity(unsigned long, ZON_ASlot_SNDFxBind*, SNF**, unsigned long);
    static void Global_ApplyCurrZoneSettings(unsigned long, const SNF_tt_GlobalRaycast*, SNF**, unsigned long);
    void GetProximity(unsigned long, ZON_tt_Area**, ZON_tt_Area**);
    void* po_Play(ZON_tt_Area*, unsigned long);
    long GetPerimeterProgression(ZON_ASlot_SNDFxBind*);
    long GetDoorProgression(ZON_ASlot_SNDFxBind*);
    long GetOccluderDoorProgression(ZON_ASlot_SNDFxBind*);
    unsigned long i_CalcVolume(MTH_tt_Curve*, float);
    unsigned long u_CalcFilter(MTH_tt_Curve*, float);
    long CalcChannelPanning(const SLib_instance*, long*, const MTH_tt_Curve*, float, const MTH_tt_Curve*, float) const;
};

// ---- 0x8017ADF0 ----
void SNF::OneFrame() {
    Global_OneFrame();
    Occluder_OneFrame();
}

// ---- 0x8017AE14 ----
void SNF::Occluder_OneFrame() {
    if (lbl_804B2AAC.count != 0) {
        void** list = (void**)fn_80040290(lbl_804A807C, lbl_804B2AAC.count * 4);
        unsigned long n = 0;
        for (unsigned long i = 0; i < lbl_804B2AAC.count; i++) {
            char* e = (char*)lbl_804B2AAC.items + i * lbl_804B2AAC.stride;
            if (fn_80025A9C(lbl_804B2A84, *(void**)(e + 4), 0)) {
                *(unsigned long*)(e + 0x10) -= 1;
                if (*(unsigned long*)(e + 0x10) == 0) {
                    list[n++] = *(void**)((char*)lbl_804B2AAC.items + i * lbl_804B2AAC.stride);
                }
            } else {
                list[n++] = *(void**)((char*)lbl_804B2AAC.items + i * lbl_804B2AAC.stride);
            }
        }
        for (unsigned long j = 0; j < n; j++) {
            fn_80025C5C(&lbl_804B2AAC, list[j]);
        }
        fn_80040488(lbl_804A807C, list);
    }
}

// ---- 0x8017AF38 .. 0x8017AF5C: tuner value cells ----
extern "C" void fn_8017AF38(unsigned long v) {
    lbl_8054D180 = v;
    SLib_Clamp<unsigned long>(lbl_8054D180, 50, 20000);
}
extern "C" unsigned long fn_8017AF4C() { return lbl_8054D180; }
extern "C" void fn_8017AF54(unsigned long v) { lbl_8054D184 = v; }
extern "C" unsigned long fn_8017AF5C() { return lbl_8054D184; }

// ---- 0x8017AF64 ----
void SNF::Occluder_RegisterMe() const {
    if (x24 && x24->x30 && (x20 & 0x0C)) {
        void* self = (void*)this;
        fn_80025B18(lbl_804B2A84, self, &self);
    }
}

// ---- 0x8017AFC0 ----
void SNF::Occluder_UnregisterMe() const {
    fn_80025C5C(lbl_804B2A84, (void*)this);
}

// ---- 0x8017AFD0 ----
void SNF::InitStaticContents() {
    fn_800258C0(lbl_804B2A84, 4, 10, 1);
    fn_800258C0(&lbl_804B2AAC, 0x10, 10, 1);
    fn_80025094(&lbl_804B2A64, 4, 100, 1);
    *(void**)(lbl_8054E004 + 0xa34) = (void*)&SNF::Occluder_u_GetFrequencyFromGlobalPosition;
    *(void**)(lbl_8054E004 + 0xa38) = (void*)&SNF::Occluder_i_TunerCallback;
}

// ---- 0x8017B054 ----
long SNF::Occluder_i_TunerCallback(unsigned long cmd, void* p) {
    if (cmd == 0) {
        lbl_8054D180 = *(unsigned long*)p;
        SLib_Clamp<unsigned long>(lbl_8054D180, 50, 20000);
    } else if (cmd == 1) {
        *(unsigned long*)p = lbl_8054D180;
    }
    if (cmd == 2) {
        lbl_8054D184 = *(unsigned long*)p;
    } else if (cmd == 3) {
        *(unsigned long*)p = lbl_8054D184;
    } else {
        return -1;
    }
    return 0;
}

// ---- 0x8017B0E8 ----
void SNF::Global_RegisterMe() const {
    Assert((x04 & 0x40) == 0, lbl_8042805C);
    void* self = (void*)this;
    fn_80025230(&lbl_804B2A64, &self);
}

// ---- 0x8017B144 ----
void SNF::Global_UnregisterMe() const {
    void* self = (void*)this;
    unsigned long idx = fn_80025638(&lbl_804B2A64, &self);
    if (idx != 0xFFFFFFFF) {
        fn_80025548(&lbl_804B2A64, idx);
    }
}

#define SNF_VecCopy1(d, s) { register char* _d = (char*)(d); register char* _s = (char*)(s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

// ---- 0x8017B194 ----
void SNF::CalcActivatorPosition() {
    MTH_tt_Vector3 local;
    MTH_tt_Vector3* p = (MTH_tt_Vector3*)fn_801D2F8C(x28, -1);
    if (p) {
        SNF_VecCopy1(&local, p);
    } else {
        fn_8001594C(&local);
    }
    x1b4 = local.z;

    SNF_VecCopy1((char*)this + 0x90, &local);
    SNF_VecCopy1((char*)this + 0x9c, &local);
    SNF_VecCopy1((char*)this + 0x120, &local);
    SNF_VecCopy1((char*)this + 0x12c, &local);
    local.z = local.z + x2c;
    GlobalToLocal((MTH_tt_Vector3*)((char*)this + 0x168), &local);

    MTH_tt_Matrix44* src = (MTH_tt_Matrix44*)fn_801D3080(x28, -1);
    if (src) {
        register char* _d = (char*)this;
        register const float* _s = (const float*)src;
        register float _b;
        register float _a;
        asm { psq_l _a, 0x0(_s), 0, 0; psq_l _b, 0x8(_s), 0, 0; psq_st _b, 0x17c(_d), 0, 0; psq_st _a, 0x174(_d), 0, 0; psq_l _a, 0x10(_s), 0, 0; psq_l _b, 0x18(_s), 0, 0; psq_st _b, 0x18c(_d), 0, 0; psq_st _a, 0x184(_d), 0, 0; psq_l _a, 0x20(_s), 0, 0; psq_l _b, 0x28(_s), 0, 0; psq_st _b, 0x19c(_d), 0, 0; psq_st _a, 0x194(_d), 0, 0; psq_l _a, 0x30(_s), 0, 0; psq_l _b, 0x38(_s), 0, 0; psq_st _b, 0x1ac(_d), 0, 0; psq_st _a, 0x1a4(_d), 0, 0 }
    } else {
        register char* _d = (char*)this;
        register float _t;
        register float _z = 0.0f;
        register float _o = 1.0f;
        asm {
            psq_st _z, 0x17c(_d), 0, 0
            ps_merge00 _t, _z, _o
            ps_merge00 _o, _o, _z
            psq_st _z, 0x18c(_d), 0, 0
            psq_st _o, 0x174(_d), 0, 0
            psq_st _t, 0x184(_d), 0, 0
            psq_st _z, 0x194(_d), 0, 0
            psq_st _o, 0x19c(_d), 0, 0
            psq_st _z, 0x1a4(_d), 0, 0
            psq_st _t, 0x1ac(_d), 0, 0
        }
    }
}

// ---- 0x8017B2E0 ----
void SNF::Prepare() {
    ComputeBuffer_Alloc();
    CalcActivatorPosition();
}

// ---- 0x8017B314 ---- per-slot zone state (records of 0x90 bytes in the SNF array)
struct SNFRec {
    char pad_00[0x3c];
    void* x3c;
    void* x40;
    void* x44;
    void* x48;
    unsigned short x4c;
    unsigned short x4e;
    void* x50;
    void* x54;
    char pad_58[0x90 - 0x58];
};

extern "C" void fn_8017B314(SNF* self, unsigned long idx) {
    SNFRec* rec = (SNFRec*)((char*)self + idx * 0x90);
    ZON_tt_Area* a44 = (ZON_tt_Area*)rec->x50;
    ZON_tt_Area* a48;
    if (rec->x4c == 0) {
        if (self->x20 & 0x02) {
            rec->x50 = 0;
            rec->x54 = 0;
        }
    } else if (rec->x4c == 1) {
        rec->x50 = self->x24->pt_GetArea(rec->x4e, idx);
        rec->x54 = 0;
    } else if (rec->x4c == 2) {
        rec->x50 = 0;
        rec->x54 = self->x24->pt_GetBind(rec->x4e, idx);
        self->GetProximity(idx, &a44, &a48);
        if (rec->x48 != a48) {
            rec->x48 = a48;
            fn_80176A24(self, rec->x40);
            if (rec->x48 == rec->x44) {
                rec->x40 = rec->x3c;
                rec->x3c = 0;
            } else {
                rec->x40 = self->po_Play(a48, idx);
            }
        }
        if (rec->x44 != a44) {
            rec->x44 = a44;
            fn_80176A24(self, rec->x3c);
            rec->x3c = self->po_Play(a44, idx);
        }
    } else if (rec->x4c == 3) {
        rec->x50 = 0;
        ZON_Zon* zone = ((SNF*)lbl_8054DE88[idx])->x24;
        rec->x54 = zone->pt_GetBind(rec->x4e, idx);
        self->GetProximity(idx, &a44, &a48);
        if (rec->x48 != a48) {
            rec->x48 = a48;
            fn_80176A24(self, rec->x40);
            if (rec->x48 == rec->x44) {
                rec->x40 = rec->x3c;
                rec->x3c = 0;
            } else {
                rec->x40 = self->po_Play(a48, idx);
            }
        }
        if (rec->x44 != a44) {
            rec->x44 = a44;
            fn_80176A24(self, rec->x3c);
            rec->x3c = self->po_Play(a44, idx);
        }
    }
}

// ---- 0x8017B534 ----
extern "C" void fn_801774D4(SNF*, ZON_ASlot_SNDFxBind*);
extern "C" void fn_8017A840(SNF*, ZON_ASlot_SNDFxBind*);

// SLib_instance virtual interface: slot 8 (vtable +0x28) sets a position (fillers keep the slot number)
struct SLib_VC {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void v8(MTH_tt_Vector3*);
};

void SNF::ApplyCurrZoneSettings(unsigned long idx) {
    SNF_Slot* s = &slot[idx];
    ZON_ASlot_SNDFxBind* slot29 = 0;
    ZON_ASlot_SNDFxBind* slot28 = 0;
    ZON_ASlot_SNDFxBind* slot27 = 0;
    unsigned short kind0 = s->kind;

    if (kind0 == 0) {
        if (x20 & 0x02) {
            ClearCurrentResult(idx);
            s->area[0] = 0;
            s->area[1] = 0;
            if (s->ch[0]) fn_80176A24(this, s->ch[0]);
            s->ch[0] = 0;
            if (s->ch[1]) fn_80176A24(this, s->ch[1]);
            s->ch[1] = 0;
        }
    } else if (kind0 == 1) {
        ClearCurrentResult(idx);
        void* a = s->x20;
        if (s->area[0] != a) {
            s->area[0] = a;
            fn_80176A24(this, s->ch[0]);
            s->ch[0] = 0;
            if (s->area[0] == s->area[1]) {
                s->ch[0] = s->ch[1];
                s->ch[1] = 0;
            } else {
                s->ch[0] = (SLib_instance*)po_Play((ZON_tt_Area*)s->area[0], idx);
            }
        }
        fn_80176A24(this, s->ch[1]);
        s->ch[1] = 0;
        s->area[1] = 0;
    } else if (kind0 == 2) {
        void* p6 = s->bind;
        slot27 = *(ZON_ASlot_SNDFxBind**)(*(char**)((char*)p6 + 8));
        Assert(slot27->x04 == 2, lbl_80428090);
        if (slot27->x0c & 1) slot29 = slot27;
        if (slot27->x08 == 3) slot28 = slot27;
        switch (slot27->x08) {
        case 0:
            fn_801774D4(this, slot27);
            break;
        case 4:
            GetPerimeterProgression(slot27);
            break;
        case 5:
            fn_8017A840(this, slot27);
            break;
        case 2:
            GetDoorProgression(slot27);
            break;
        case 3:
            GetOccluderDoorProgression(slot27);
            break;
        default:
            slot27 = 0;
            slot29 = 0;
            slot28 = 0;
            ClearCurrentResult(idx);
            break;
        }
    } else if (kind0 == 3) {
        void* p6 = s->bind;
        slot27 = *(ZON_ASlot_SNDFxBind**)(*(char**)((char*)p6 + 8));
        Assert(slot27->x04 == 2, lbl_80428090);
        s->fade = ((SNF*)lbl_8054DE88[idx])->slot[idx].fade;
        SNF_VecCopy1(&s->pos[0], &((SNF*)lbl_8054DE88[idx])->slot[idx].pos[0]);
        SNF_VecCopy1(&s->pos[1], &((SNF*)lbl_8054DE88[idx])->slot[idx].pos[1]);
        if (slot27->x08 == 3) slot28 = slot27;
        if (slot27->x0c & 1) {
            slot29 = slot27;
            s->x2c = ((SNF*)lbl_8054DE88[idx])->slot[idx].x2c;
        }
    }

    SLib_Clamp<float>(s->fade, 0.0f, 1.0f);
    if (slot27) {
        s->vol[0] = i_CalcVolume(slot27->x18, 1.0f - s->fade);
        s->vol[1] = i_CalcVolume(slot27->x1c, s->fade);
    }
    if (slot28) {
        s->lim[0] = u_CalcFilter(slot28->x20, 1.0f - s->fade);
        s->lim[1] = u_CalcFilter(slot28->x24, s->fade);
    }
    if (slot29) {
        CalcChannelPanning(s->ch[0], s->pan[0], slot29->x30, s->x2c, slot29->x28, s->fade);
        CalcChannelPanning(s->ch[1], s->pan[1], slot29->x30, 180.0f + s->x2c, slot29->x2c, 1.0f - s->fade);
    }

    for (unsigned long k = 0; k < 2; k++) {
        if (s->ch[k] == 0) continue;
        s->ch[k]->x78 += s->vol[k];
        if (slot29) {
            unsigned long kind = s->ch[k]->x1e0;
            switch (kind) {
            case 4:
                s->ch[k]->SetChannelVolume(2, s->pan[k][2] + s->vol[k]);
                s->ch[k]->SetChannelVolume(3, s->pan[k][3] + s->vol[k]);
            case 2:
            case 3:
                s->ch[k]->SetChannelVolume(0, s->pan[k][0] + s->vol[k]);
                s->ch[k]->SetChannelVolume(1, s->pan[k][1] + s->vol[k]);
                break;
            default:
                s->pan[k][0] = 0;
                s->pan[k][1] = 0;
                s->pan[k][2] = 0;
                s->pan[k][3] = 0;
                break;
            }
        } else {
            s->pos[k].z = x1b4;
            ((SLib_VC*)s->ch[k])->v8(&s->pos[k]);
        }
        if (slot28) {
            unsigned long cur = s->ch[k]->x7c;
            unsigned long lim = s->lim[k];
            s->ch[k]->x7c = (cur < lim) ? cur : lim;
        }
    }
}

// ---- 0x8017BA1C ----
struct ViD { static long b_OBJCanApply(OBJ*, unsigned char*); };

unsigned long SNF::Global_u_GetActiveList(SNF** out) {
    unsigned long count;
    unsigned long n = 0;
    count = lbl_804B2A64.count;
    for (unsigned long i = 0; i < count; i++) {
        SNF* s = *(SNF**)((char*)lbl_804B2A64.items + i * lbl_804B2A64.stride);
        s->Assert((s->x04 & 0x40) == 0, lbl_8042805C);
        if (s->x04 & 0x40) continue;
        void* bind = *(void**)((char*)s + 0x18);
        if (bind == 0) continue;
        if (!ViD::b_OBJCanApply(lbl_8054DD84, (unsigned char*)bind)) continue;
        out[n++] = s;
    }
    fn_80025170(&lbl_804B2A64);
    return n;
}

// ---- 0x8017BAE8 ----
void SNF::Global_UpdateZoneId(SNF** list, unsigned long n, SNF_tt_GlobalRaycast* out) {
    memset(out, 0, 0x18);
    for (unsigned long i = 0; i < n; i++) {
        SNF* s = list[i];
        s->ComputeBuffer_Alloc();
        s->CalcActivatorPosition();
        SNF_tt_GlobalRaycast tmp;
        if (fn_8012878C(s, &tmp)) {
            for (unsigned long k = 0; k < 2; k++) {
                if (out->s[k].x8 == 0) {
                    memcpy(&out->s[k], &tmp.s[k], 0xc);
                } else if (tmp.s[k].x8 != 0) {
                    if (tmp.s[k].x4 > out->s[k].x4) {
                        memcpy(&out->s[k], &tmp.s[k], 0xc);
                    }
                }
            }
        }
    }
}

// ---- 0x8017BBDC ----
void SNF::Global_GetProximity(unsigned long a, ZON_ASlot_SNDFxBind* bind, SNF** list, unsigned long count) {
    void* m;
    SNF* tbl = (SNF*)lbl_8054DE88[a];
    MTH_tt_Vector3 A[2];
    MTH_tt_Vector3 T[2];
    if (!tbl->b_CalcProximityTestPoint(bind, &A[0], &A[1])) return;
    m = fn_80128430(tbl->x24);
    MTH_TrMatrixVec3Transform(&T[0], (const MTH_tt_TrMatrix*)m, &A[0]);
    MTH_Vec3Add(&T[0], &T[0], (MTH_tt_Vector3*)((char*)m + 0x80));
    tbl->LocalToGlobal(&T[1], &A[1]);
    for (unsigned long j = 0; j < 2; j++) {
        ((SNFProxPair*)lbl_804B2A28)[a].e[j].s = 0;
        ((SNFProxPair*)lbl_804B2A28)[a].e[j].matid = 0xFFFF;
        ((SNFProxPair*)lbl_804B2A28)[a].e[j].flag = 0;
        ((SNFProxPair*)lbl_804B2A28)[a].e[j].dist = 0.0f;
        for (unsigned long k = 0; k < count; k++) {
            SNF* s = list[k];
            s->x1b8 = a;
            s->GlobalToLocal(&A[j], &T[j]);
            ViD_tt_RayCast ray;
            if (s->b_GeometryHitTest(&A[j], &ray)) {
                unsigned long mid = s->x24->x30->GMatID(a, ray.x30, ray.x34);
                if (ray.dist > ((SNFProxPair*)lbl_804B2A28)[a].e[j].dist || ((SNFProxPair*)lbl_804B2A28)[a].e[j].flag == 0) {
                    ((SNFProxPair*)lbl_804B2A28)[a].e[j].flag = 1;
                    ((SNFProxPair*)lbl_804B2A28)[a].e[j].s = s;
                    ((SNFProxPair*)lbl_804B2A28)[a].e[j].matid = (unsigned short)mid;
                    ((SNFProxPair*)lbl_804B2A28)[a].e[j].dist = ray.dist;
                }
            }
        }
    }
}

// ---- 0x8017BD80 ----
#define SNF_RecAt(p) (&((SNFRec*)(p))[idx])
void SNF::Global_ApplyCurrZoneSettings(unsigned long idx, const SNF_tt_GlobalRaycast* rc, SNF** list, unsigned long count) {
    SNFProxEntry* ent = &lbl_804B2A28[idx * 2];
    for (unsigned long k = 0; k < count; k++) {
        SNF* s = list[k];
        unsigned long call = 0;
        s->x1b8 = idx;
        if (rc->s[0].x0 == s) {
            if (SNF_RecAt(s)->x4e != rc->s[0].xa) {
                SNF_RecAt(s)->x4e = rc->s[0].xa;
                call = 1;
                SNF_RecAt(s)->x4c = rc->s[0].x8;
            }
        } else if (rc->s[0].x0 != 0) {
            if (rc->s[0].x8 == 2) {
                if (ent[0].s != s && ent[1].s != s) {
                    if (SNF_RecAt(s)->x4c != 0) {
                        SNF_RecAt(s)->x4c = 0;
                        SNF_RecAt(s)->x4e = 0xFFFF;
                        call = 1;
                    }
                } else {
                    if (SNF_RecAt(s)->x4c != 3 || SNF_RecAt(s)->x4e != rc->s[0].xa) {
                        SNF_RecAt(s)->x4c = 3;
                        SNF_RecAt(s)->x4e = rc->s[0].xa;
                        call = 1;
                    }
                }
            } else {
                if (SNF_RecAt(s)->x4c != 0) {
                    SNF_RecAt(s)->x4c = 0;
                    SNF_RecAt(s)->x4e = 0xFFFF;
                    call = 1;
                }
            }
        } else {
            if (SNF_RecAt(s)->x4c != 0) {
                SNF_RecAt(s)->x4c = 0;
                SNF_RecAt(s)->x4e = 0xFFFF;
                call = 1;
            }
        }
        if (call) fn_8017B314(s, idx);
        s->ApplyCurrZoneSettings(idx);
    }
}
#undef SNF_RecAt

// ---- 0x8017BF20 ----
ZON_ASlot_SNDFxBind::OK3::OK3() {
    MTH_SetDefaultBox((MTH_tt_Box*)this);
    kid[0] = 0;
    kid[1] = 0;
    x2c = 0;
}

// ---- 0x8017BF60 ----
ZON_ASlot_SNDFxBind::OK3::~OK3() {
    if (x2c) fn_800403C4(lbl_804A807C, x2c);
    if (kid[0]) delete kid[0];
    if (kid[1]) delete kid[1];
}

// ---- 0x8017BFF4 ----
ZON_ASlot_SNDFxBind::OK3* ZON_ASlot_SNDFxBind::OK3::po_Duplicate() {
    OK3* d = (OK3*)fn_8001CBD8(lbl_804A807C, 0x30);
    if (d) d = (OK3*)__ct__Q219ZON_ASlot_SNDFxBind3OK3Fv(d);
    memcpy(d, this, 0x24);
    if (x2c) {
        d->x2c = (unsigned short*)fn_8001CBD8(lbl_804A807C, (x2c[0] + 1) * 2);
        memcpy(d->x2c, x2c, (x2c[0] + 1) * 2);
    }
    if (kid[0]) d->kid[0] = kid[0]->po_Duplicate();
    if (kid[1]) d->kid[1] = kid[1]->po_Duplicate();
    return d;
}

// ---- 0x8017C0BC ----
unsigned char* ZON_ASlot_SNDFxBind::OK3::pu8_LoadFromBuffer(unsigned char* src) {
    unsigned char* p = src;
    unsigned short i;
    p = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)this, p);
    unsigned short n = fn_8002CC1C(&p, 2, 0);
    if (n != 0) {
        x2c = (unsigned short*)fn_8001CBD8(lbl_804A807C, (n + 1) * 2);
        x2c[0] = n;
        for (i = 0; i < x2c[0]; i++) {
            x2c[i + 1] = fn_8002CC1C(&p, 2, 0);
        }
    }
    unsigned short m = fn_8002CC1C(&p, 2, 0);
    if (m != 0) {
        for (i = 0; i < m; i++) {
            OK3* c = (OK3*)fn_8001CBD8(lbl_804A807C, 0x30);
            if (c) c = (OK3*)__ct__Q219ZON_ASlot_SNDFxBind3OK3Fv(c);
            kid[i] = c;
            p = kid[i]->pu8_LoadFromBuffer(p);
        }
    }
    return p;
}
