// SLib (sound library) instance / hole helpers, constructor, destructors and update, engine functions 0x801BD65C-0x801BDE84.
// SLib object: vptr at +0x00, InstanceList<SLib_smp_instance,128> at +0x08, InstanceList<SLib_smx_instance,64> at +0x810,
// InstanceList<SLib_mic_instance,32> at +0x918, prefetch at +0xA68, routing at +0xA3C, sound variable manager at +0x9CC.
// SLib_hole_instance: float remaining time at +0x230.

class SLib_smp_instance;
class SLib_smx_instance;
class SLib_mic_instance;

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_802A5A10(void* p);                 // global operator delete (not yet named)

// Bytes per list slot: 0x10 in the sample list, 4 in the mixer / microphone lists.
template <class T> struct SLib_ListSlot { enum { size = 4 }; };
template <> struct SLib_ListSlot<SLib_smp_instance> { enum { size = 0x10 }; };

class SLib {
public:
    // vptr, N slots, count (sizes 0x808 / 0x108 / 0x88)
    template <class T, int N> class InstanceList {
    public:
        InstanceList() {
            count = 0;
            memset(slots, 0, sizeof(slots));
        }
        virtual ~InstanceList();
        static void operator delete(void* p) { fn_802A5A10(p); }
        char slots[N * SLib_ListSlot<T>::size];
        unsigned long count;
    };
};

template <class T, int N> SLib::InstanceList<T, N>::~InstanceList() {}

class SLib_hole_instance {
public:
    float f_GetTotalTime();
    char pad[0x230];
    float remaining;                                  // +0x230
};

extern char lbl_804A807C[0x480];                      // engine heap (K3D heap manager)
extern char lbl_804501A0[0x58];                       // vtable of SLib
extern char lbl_8044F2A8[0x14];                       // vtable of a SLib object created at fn_801BDC70 (+0x0C)
extern void* lbl_8054E000;                            // global SLib sub-object (+0x10 -> 0x0C vtable calls)
extern void* lbl_8054E004;                            // global pointer to the SLib instance
extern void* lbl_8054E008;
extern void* lbl_8054E010;

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802A5A10(void* p);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" void fn_80025044(void* p, long flag);
extern "C" void fn_80025120(void* p);
extern "C" void fn_80025884(void* p);
extern "C" void fn_800258C0(void* p, long a, long b, long c);
extern "C" void fn_801BCF10(char* self, unsigned short type);
extern "C" char* fn_801BCF34(char* self, short flag);
extern "C" void fn_801BB444(void* self, long flag);
extern "C" void fn_801C86CC(void* self);
extern "C" void* fn_801CC424();
extern "C" void* fn_801CC470();
extern "C" void* fn_801C9768(void* p);
extern "C" void fn_801E9080(void* self, unsigned long mask, long zero);
extern "C" void fn_801E9C3C(void* self, void* p);
extern "C" void* fn_801EC0EC();
extern "C" void fn_801D0FDC();
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void Create__15SLib_InstanceIdFv(void* self);
extern "C" void InitTemp__10SLib_codecFv(void* self);
extern "C" void DestroyTemp__10SLib_codecFv(void* self);
extern "C" void GlobalReset__16SLib_insert_userFv();
extern "C" void DestroyAllTimeStamps__17SLib_set_instanceFv(void* self);
extern "C" void b_Create__13SLib_prefetchFv(void* self);
extern "C" void Destroy__13SLib_prefetchFv(void* self);
extern "C" void Reinit__13SLib_prefetchFv(void* self);
extern "C" void* __ct__15SLib_prefetch_SFv(void* self);
extern "C" void* __ct__15SLib_aux_slot_SFv(void* self);
extern "C" void* __ct__27SLib_sound_variable_managerFv(void* self);
extern "C" void __dt__27SLib_sound_variable_managerFv(void* self, long flag);
extern "C" void Reinit__27SLib_sound_variable_managerFv(void* self);
extern "C" void Destroy__12SLib_routingFP4SLib(void* self, void* slib);
extern "C" void __dt__12SLib_routingFv(void* self, long flag);


// ---- 0x801BD65C: returns 0
extern "C" long fn_801BD65C() { return 0; }

// ---- 0x801BD664: empty
extern "C" void fn_801BD664() {}

// ---- 0x801BD668: f_GetTotalTime__18SLib_hole_instanceFv
float SLib_hole_instance::f_GetTotalTime() {
    if (remaining > 0.0f) return remaining;
    return 0.0f;
}

// ---- 0x801BD680 .. 0x801BD6A0: empty stubs of SLib (StreamKick, StreamReinit, StreamUnlock, StreamLock,
// SetCallingObject, PrivUnpause, PrivPause, Virtualize, DetachAllChildren)
extern "C" void fn_801BD680() {}
extern "C" void fn_801BD684() {}
extern "C" void fn_801BD688() {}
extern "C" void fn_801BD68C() {}
extern "C" void fn_801BD690() {}
extern "C" void fn_801BD694() {}
extern "C" void fn_801BD698() {}
extern "C" void fn_801BD69C() {}
extern "C" void fn_801BD6A0() {}

// SLib constructor (SLib::SLib, still unnamed). Modelled as SLib_Body: the SLib vptr is stored first (base
// SLib_VtHolder), then the three instance lists are constructed (vptr, count = 0, slots cleared), then the body.
// Virtual slots of SLib used here (slot i at 8 + 4*i): 19 (+0x54) takes (index, -1).
struct SLib_V {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(unsigned long i, long v);
};
struct SLib_VtHolder {
    void* vt;
    SLib_VtHolder() { vt = lbl_804501A0; }
};
struct SLib_Body : SLib_VtHolder {
    unsigned long x04;
    SLib::InstanceList<SLib_smp_instance, 128> smp;   // +0x008
    SLib::InstanceList<SLib_smx_instance, 64> smx;    // +0x810
    SLib::InstanceList<SLib_mic_instance, 32> mic;    // +0x918
    SLib_Body() {
        char* self = (char*)this;
        fn_80025884(self + 0x9AC);
        *(unsigned long*)(self + 0x9F0) = 1;
        *(float*)(self + 0x9DC) = 1.0f;
        *(float*)(self + 0x9E0) = 1.0f;
        *(float*)(self + 0x9E4) = 1.0f;
        *(float*)(self + 0x9EC) = 10.0f;
        *(unsigned long*)(self + 0x04) = 0;
        *(unsigned long*)(self + 0x9F8) = 0;
        *(unsigned long*)(self + 0x9D8) = 0;
        *(unsigned long*)(self + 0x9A0) = 0;
        *(unsigned long*)(self + 0x9A4) = 0;
        *(unsigned long*)(self + 0x9E8) = 0;
        lbl_8054E000 = 0;
        lbl_8054E010 = 0;
        lbl_8054E008 = 0;
        *(unsigned long*)(self + 0xA3C) = 0;
        memset(self + 0xA54, 0, 0x10);
        *(unsigned long*)(self + 0xA68) = 0;
        lbl_8054E004 = self;
        *(float*)(self + 0x9D0) = 0.016666668f;
        *(float*)(self + 0x9D4) = 0.016666668f;
        *(unsigned long*)(self + 0x9A8) = 0;
        for (unsigned long i = 0; i < 5; i++) {
            ((SLib_V*)this)->v19(i, -1);
        }
        *(unsigned long*)(self + 0xA00) = 8;
        *(unsigned long*)(self + 0x9FC) = 0;
        *(unsigned long*)(self + 0xA64) = 0x00A00000;
        *(unsigned long*)(self + 0xA34) = 0;
        *(unsigned long*)(self + 0xA28) = 0;
        *(unsigned long*)(self + 0xA2C) = 0;
        memset(self + 0xA04, 0, 0x18);
        *(float*)(self + 0xA1C) = 0.0f;
        *(float*)(self + 0xA20) = 0.0f;
        *(unsigned long*)(self + 0x9C8) = 0;
        *(unsigned long*)(self + 0x9CC) = 0;
    }
};

// ---- 0x801BD6A4: SLib constructor. The only caller (fn_801E4338, a derived constructor) passes the object in r3
// and ignores the result. A placement new would add a null check on the object, which a real constructor does not
// have; returning SLib_Body by value constructs it in place in the caller's r3 block with no check. The original
// returns this (final mr r3,r29), which this form cannot produce.
// NONMATCHING: 98.8% missing final mr r3,r29 (return this) - logic verified block by block. A real
// constructor (SLib::SLib returns this, no null check) would give it once the symbol is renamed from fn_801BD6A4 to
// __ct__4SLibFv (untested); a placement new into the caller's object adds a null check (93.8%), the by-value form none.
#pragma always_inline on
#ifdef RS2_NATIVE
// PC: a by-value return takes the hidden result pointer in x8 on ARM64, not as the first argument: construct in
// place in the caller's object and return it.
struct SLib_BodyPlace : SLib_Body {
    void* operator new(__SIZE_TYPE__, void* p) { return p; }
};
extern "C" char* fn_801BD6A4(char* self) {
    new (self) SLib_BodyPlace;
    return self;
}
#else
extern "C" SLib_Body fn_801BD6A4() {
    return SLib_Body();
}
#endif

#pragma always_inline reset
// ---- 0x801BD834: empty
extern "C" void fn_801BD834() {}

// 0x801BD838 / 0x801BD87C / 0x801BD8C0: InstanceList<smp,128> / <smx,64> / <mic,32> destructors, emitted from the
// out-of-line template destructor above (deleting form calls the class operator delete = fn_802A5A10).

// ---- 0x801BD904: SLib destructor (returns this)
extern "C" char* fn_801BD904(char* self, short flag) {
    if (self) {
        char* m = self + 0x9AC;
        if (m) fn_80025044(m, 0);
        ((SLib::InstanceList<SLib_mic_instance, 32>*)(self + 0x918))->SLib::InstanceList<SLib_mic_instance, 32>::~InstanceList();
        ((SLib::InstanceList<SLib_smx_instance, 64>*)(self + 0x810))->SLib::InstanceList<SLib_smx_instance, 64>::~InstanceList();
        ((SLib::InstanceList<SLib_smp_instance, 128>*)(self + 0x08))->SLib::InstanceList<SLib_smp_instance, 128>::~InstanceList();
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Virtual-call views for Destroy: slot 0 (+8) is the deleting destructor, slot 2 (+0x10) is a close/stop call.
struct SLib_DelV { virtual void del(long flag); };
struct SLib_SlotV { virtual void del(long flag); virtual void v1(); virtual void stop(); };
struct SLib_DelVt0C { char hdr[0xC]; virtual void del(long flag); };

// SLib fields used by Destroy.
struct SLib_Dying {
    char pad0[0x9AC];
    char sndWork[0x1C];                      // +0x9AC
    void* p9C8;                              // +0x9C8
    void* mgr9CC;                            // +0x9CC
    char pad1[0xA04 - 0x9D0];
    void* curve[2][2];                       // +0xA04
    char pad2[0xA3C - 0xA14];
    void* routing;                           // +0xA3C
    char pad3[0xA54 - 0xA40];
    SLib_SlotV* slot[4];                     // +0xA54
    char pad4[4];
    SLib_DelV* prefetch;                     // +0xA68
};

// NONMATCHING: 97.9% loop-1 slot pointer in r28 not r27 and the 0x9CC load scheduled before the 0x9C8 store
// ---- 0x801BD990: SLib::Destroy()
extern "C" void Destroy__4SLibFv(SLib_Dying* self) {
    unsigned long i, j;
    if (self->prefetch) Destroy__13SLib_prefetchFv(self->prefetch);
    if (self->prefetch) {
        self->prefetch->del(1);
    }
    self->prefetch = 0;
    fn_801C86CC(self);
    void* ts = fn_801CC470();
    DestroyAllTimeStamps__17SLib_set_instanceFv(ts);
    if (lbl_8054E000) {
        if (lbl_8054E000) {
            ((SLib_DelVt0C*)lbl_8054E000)->del(1);
        }
    }
    lbl_8054E000 = 0;
    if (self->routing) {
        Destroy__12SLib_routingFP4SLib(self->routing, self);
        __dt__12SLib_routingFv(self->routing, 1);
    }
    self->routing = 0;
    for (i = 0; i < 4; i++) {
        if (self->slot[i]) {
            self->slot[i]->stop();
        }
        if (self->slot[i]) {
            self->slot[i]->del(1);
        }
        self->slot[i] = 0;
    }
    void* codec = fn_801EC0EC();
    DestroyTemp__10SLib_codecFv(codec);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (self->curve[i][j]) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->curve[i][j]);
            self->curve[i][j] = 0;
        }
    }
    if (self->p9C8) fn_801E9C3C(self, self->p9C8);
    self->p9C8 = 0;
    if (self->mgr9CC) __dt__27SLib_sound_variable_managerFv(self->mgr9CC, 1);
    self->mgr9CC = 0;
    fn_80025120(self->sndWork);
    fn_801D0FDC();
}

// ---- 0x801BDB50: SLib_prefetch destructor (returns this)
extern "C" char* __dt__13SLib_prefetchFv(char* self, short flag) {
    if (self) {
        if (self + 0x14) fn_80025044(self + 0x14, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801BDBB8: SLib_hole destructor (returns this)
extern "C" char* __dt__9SLib_holeFv(char* self, short flag) {
    if (self) {
        fn_801BCF34(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801BDC14: SLib_aux_slot_S destructor (returns this)
extern "C" char* __dt__15SLib_aux_slot_SFv(char* self, short flag) {
    if (self) {
        fn_801BB444(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Aux slot object: vptr at +0x00, slot 1 (+0x0C) = Init(SLib*, index).
struct SLib_AuxV {
    virtual void v0();
    virtual void v1(char* slib, unsigned long index);
};
// Object with its vptr at +0x0C (vtable slot 7 = +0x24 used by AfterLoading).
struct SLib_ObjVt0C {
    char hdr[0xC];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
};

// ---- 0x801BDC70: SLib::b_Create(unsigned long) (returns 1)
extern "C" long fn_801BDC70(char* self) {
    Create__15SLib_InstanceIdFv(self);
    void* codec = fn_801CC424();
    InitTemp__10SLib_codecFv(codec);
    GlobalReset__16SLib_insert_userFv();
    fn_800258C0(self + 0x9AC, 4, 1000, 1);
    if (*(char**)(self + 0xA68) == 0) {
        char* p = (char*)fn_80076B78(0x34);
        if (p) p = (char*)__ct__15SLib_prefetch_SFv(p);
        *(void**)(self + 0xA68) = p;
        b_Create__13SLib_prefetchFv(p);
    }
    char* o = (char*)fn_80076B78(0x14);
    if (o) {
        fn_801BCF10(o, 4);
        *(void**)(o + 0x0C) = lbl_8044F2A8;
        *(float*)(o + 0x10) = 0.0f;
    }
    lbl_8054E000 = o;
    char* r = (char*)fn_80076B78(0x2658);
    if (r) r = (char*)fn_801C9768(r);
    *(void**)(self + 0xA3C) = r;
    for (unsigned long i = 0; i < 4; i++) {
        char* a = (char*)fn_80076B78(0x634);
        if (a) a = (char*)__ct__15SLib_aux_slot_SFv(a);
        *(void**)(self + 0xA54 + i * 4) = a;
        (*(SLib_AuxV**)(self + 0xA54 + i * 4))->v1(self, i);
    }
    char* s = (char*)fn_80076B78(0x20);
    if (s) s = (char*)__ct__27SLib_sound_variable_managerFv(s);
    *(void**)(self + 0x9CC) = s;
    return 1;
}

// ---- 0x801BDDA4: SLib::Reinit() (unnamed in the packet)
extern "C" void fn_801BDDA4(char* self) {
    unsigned long m = *(unsigned long*)(self + 0x9A0) & 0xE;
    if (m) fn_801E9080(self, m, 0);
    fn_801C86CC(self);
    Reinit__13SLib_prefetchFv(*(char**)(self + 0xA68));
    Reinit__27SLib_sound_variable_managerFv(*(char**)(self + 0x9CC));
}

// ---- 0x801BDDFC: SLib::AfterLoading()
extern "C" void AfterLoading__4SLibFv(char* self) {
    for (unsigned long i = 0; i < *(unsigned long*)(self + 0x9B8); i++) {
        char* e = *(char**)(self + 0x9AC) + i * *(unsigned long*)(self + 0x9B0) + 4;
        char* obj = e ? *(char**)e : 0;
        if (!(*(unsigned short*)(obj + 0x06) & 1)) {
            ((SLib_ObjVt0C*)obj)->v7();
        }
    }
}
