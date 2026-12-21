// MDF ref helpers, ViD_S async LoadList thread, ACT blend time, callback registration (packet D0414).
// Engine 0x801233EC-0x80123DFC (main.dol).
#include "LyN/lyn.h"

struct MDF { char pad0000[0x14]; unsigned long ref14; };   // +0x14: ref word (0 = not registered)
struct OBJ;

// ViD engine manager as seen from the LoadList code: vtable slots 0..9 (+0x08 .. +0x2C), sub0C at +0x0C.
class ViD {
public:
    virtual void slot0();                             // +0x08 slot 0 (dtor, called as __dt__3ViDFv)
    virtual void LoadList_CreateThread(void* ptmf);   // +0x0C slot 1
    virtual void slot2();                             // +0x10 slot 2
    virtual void slot3();                             // +0x14 slot 3
    virtual void slot4();                             // +0x18 slot 4
    virtual void LoadList_RunYield();                 // +0x1C slot 5
    virtual float slot6();                            // +0x20 slot 6
    virtual void b_LoadList_Throttle(unsigned long);  // +0x24 slot 7
    virtual void slot8();                             // +0x28 slot 8
    virtual void GetEngineVersionInfo();              // +0x2C slot 9
    char pad0004[0x8];
    char* sub0C;                                      // +0x0C
    void RegRefAdd(OBJ* o);
    long b_Create(unsigned long);
    long b_LoadList_HasAsync();
};

// Object behind lbl_8054DD80: slots 26 (+0x70), 27 (+0x74) and 28 (+0x78, returns an object with a pointer at +4).
struct LoadMgrObj { long pad0; void* p4; };
class LoadMgr {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void f25();
    virtual void Begin();                // +0x70
    virtual void End();                  // +0x74
    virtual LoadMgrObj* GetObj();        // +0x78
};

typedef void (*ThrottleFn)();
typedef void (ViD::*VidPtmf)();

extern char lbl_804A807C[0x480];
extern "C" void* fn_800403C4(void* heap, void* p);

class ViD_S {
public:
    ViD_S();
    ~ViD_S();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

extern void* lbl_8054DD84;                  // ViD singleton (universe)
extern LoadMgr* lbl_8054DD80;
extern void* lbl_8054DDF0;                  // script-VM globals (pointer)
extern char* lbl_8054DE18;
extern char** lbl_8054DE1C;
extern unsigned long lbl_8054DE20;
extern unsigned long lbl_8054DE24;
extern unsigned long lbl_8054DE80;
extern float lbl_8054DE84;
extern char lbl_8044D358[];
extern char lbl_80427518[];
extern char* lbl_8054D178;
extern char* lbl_8054E178;

class MEM_Manager_Concrete_WII { public: void RegisterThread(); void UnregisterThread(); };
struct ACT { float f32_FindBlendTime(unsigned long idx, float t); };

extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);
extern "C" void fn_8007E434(long);
extern "C" void* fn_800249D0(void* o, void* a2, void* a3, void* a4, long mode, long a6, long a7);
extern "C" void* fn_8003DDE0(void* v);
extern "C" void fn_8003CFAC(void* a, void* b);
extern "C" float fn_800279B0();
extern "C" void OSYieldThread(void);
extern "C" void __ct__3ViDFv(void* self);
extern "C" void __dt__3ViDFv(void* self, short flags);
extern "C" void* BIG_SetThrottleCallback__FPFv_v(ThrottleFn f);
extern "C" ThrottleFn SetThrottleCallback__3K3DFPFv_v(void* k3d, ThrottleFn f);
extern "C" void* pt_FindSignalTrack__3EVEFRC23EVE_tt_ListSignalTracksUl(void* list, unsigned long key);
extern "C" long b_GetSignalsAroundFrame__3EVEFRC18EVE_tt_SignalTrackUsR21EVE_tt_SignalInterval(void* track, unsigned short frame, void* out);
extern "C" float fn_8019647C(void* a, void* b, void* c, float t);

// Resolve the pending request packed in the state word (common prologue of every native), as in VIS/render.
#define MDF_RESOLVE_PENDING()                                                                                  \
    {                                                                                                          \
        char* s_ = (char*)lbl_8054DDF0 + 0x20000;                                                              \
        unsigned long v_ = *(unsigned long*)(s_ + 0x380c);                                                     \
        if (v_ & 1) {                                                                                          \
            if (v_ & 0x10000) {                                                                                \
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(                                \
                    lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17,        \
                    (unsigned short)((v_ & 0xffff) >> 1));                                                     \
            } else {                                                                                           \
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(                                \
                    lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17,                      \
                    (unsigned short)((v_ & 0xffff) >> 1));                                                     \
            }                                                                                                  \
        }                                                                                                      \
    }

// Dequeue the current target (the next one moves into its place).
#define MDF_DEQUEUE(dst)                                                                                       \
    {                                                                                                          \
        (dst) = (char*)*(void**)((char*)lbl_8054DDF0 + 0x2380c);                                               \
        *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810);                   \
    }


// ---- 0x801233EC  MDF_MdfRefGet_C
unsigned long MDF_MdfRefGet_C(MDF* m) {
    if (m->ref14 == 0) {
        ((ViD*)lbl_8054DD84)->RegRefAdd((OBJ*)m);
    }
    return m->ref14;
}

// ---- 0x80123430  (VM native: register an MDF reference in the ref tables, returns pc + 4)
extern "C" char* fn_80123430(char* pc) {
    char* s_ = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long v_ = *(unsigned long*)(s_ + 0x380c);
    if (v_ & 1) {
        if (v_ & 0x10000) {
            v_ = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17,
                             (unsigned short)((v_ & 0xffff) >> 1));
        } else {
            v_ = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17,
                             (unsigned short)((v_ & 0xffff) >> 1));
        }
    }
    *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810);
    unsigned long ref = MDF_MdfRefGet_C((MDF*)v_);
    *(unsigned long*)(lbl_8054DE18 + lbl_8054DE20) = ref;
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return pc + 4;
}

// ---- 0x80123528  empty virtual (ViD_S slot 8)
extern "C" void fn_80123528(char* self) {
}

// ---- 0x8012352C  ViD_S::ViD_S()
ViD_S::ViD_S() {
    __ct__3ViDFv(this);
    *(void**)this = lbl_8044D358;
}

// ---- 0x80123568  tail call to ViD::b_Create
extern "C" long fn_80123568(ViD* self, unsigned long x) {
    return self->b_Create(x);
}

// ---- 0x8012356C  LoadListAsync_IOIdle: ViD::LoadList_RunYield()
extern "C" void fn_8012356C() {
    ((ViD*)lbl_8054DD84)->LoadList_RunYield();
}

// ---- 0x80123580  LoadListAsync_Throttle()
void LoadListAsync_Throttle() {
    ((ViD*)lbl_8054DD84)->b_LoadList_Throttle(0);
}

// ---- 0x80123598  thread body: runs the LoadList worker with the throttle hooks installed
extern "C" void* fn_80123598(void* arg) {
    ((MEM_Manager_Concrete_WII*)lbl_804A807C)->RegisterThread();
    // Quantisation-register setup (hand-written asm, same as the SDK's OSInitFastCast): GQR2..GQR5 = types 4..7, GQR6 = 0x0F070F07.
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr GQR2, r3
        li r3, 5
        oris r3, r3, 5
        mtspr GQR3, r3
        li r3, 6
        oris r3, r3, 6
        mtspr GQR4, r3
        li r3, 7
        oris r3, r3, 7
        mtspr GQR5, r3
    }
    {
        register unsigned long q6 = 0x0F070F07;
        asm { mtspr GQR6, q6 }
    }
    VidPtmf pm = *(VidPtmf*)(*(char**)arg);
    void* savedGlobal = fn_8003DDE0((void*)fn_8012356C);
    ThrottleFn savedBig = (ThrottleFn)BIG_SetThrottleCallback__FPFv_v((ThrottleFn)LoadListAsync_Throttle);
    ThrottleFn savedK3D = SetThrottleCallback__3K3DFPFv_v(lbl_8054E178, (ThrottleFn)LoadListAsync_Throttle);
    ((ViD*)lbl_8054DD84)->b_LoadList_Throttle(1);
    lbl_8054DD80->Begin();
    LoadMgrObj* o = lbl_8054DD80->GetObj();
    fn_8003CFAC(o->p4, lbl_8054D178);
    (((ViD*)lbl_8054DD84)->*pm)();
    lbl_8054DD80->End();
    fn_8003DDE0(savedGlobal);
    BIG_SetThrottleCallback__FPFv_v(savedBig);
    SetThrottleCallback__3K3DFPFv_v(lbl_8054E178, savedK3D);
    ((MEM_Manager_Concrete_WII*)lbl_804A807C)->UnregisterThread();
    return 0;
}

// ---- 0x801236EC  ViD_S::LoadList_CreateThread(ptmf): starts the LoadList thread, yields once
extern "C" void fn_801236EC(char* self, void* ptmf) {
    unsigned long* t = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long v;
    if (t) {
        v = t[*(unsigned long*)(heap + 0x388)];
    } else {
        v = 0;
    }
    unsigned long user = *(unsigned long*)(heap + v * 0x2C + 0x3C);
    void* h = fn_800400DC(heap, 0x64, (void*)user);
    if (h) {
        h = fn_800249D0(h, (void*)fn_80123598, lbl_80427518, ptmf, 3, 0x4000, 1);
    }
    *(void**)(self + 0x2024) = h;
    lbl_8054DE80 = *(unsigned long*)((char*)h + 0x58);
    OSYieldThread();
}

// ---- 0x80123798  tail call OSYieldThread (ViD_S slot 4)
extern "C" void fn_80123798(char* self) {
    OSYieldThread();
}

// ---- 0x8012379C  RunYield: yield, then b_LoadList_Throttle(1)  (ViD_S slot 5)
extern "C" void fn_8012379C(ViD* self) {
    OSYieldThread();
    self->b_LoadList_Throttle(1);
}

// ---- 0x801237E0  b_LoadList_Throttle(flag): time-gated yield while a LoadList is async  (ViD_S slot 7)
extern "C" unsigned long fn_801237E0(char* self, unsigned long flag) {
    unsigned long r = 0;
    if (((ViD*)lbl_8054DD84)->b_LoadList_HasAsync()) {
        if (flag != 0) {
            lbl_8054DE84 = fn_800279B0();
        } else {
            float now = fn_800279B0();
            r = (now - lbl_8054DE84) > *(float*)(self + 0x2058);
            if (r) {
                if (*(unsigned long*)(self + 0x2048) == 2) {
                    ((ViD*)lbl_8054DD84)->LoadList_RunYield();
                }
            }
        }
    }
    return r;
}

// ---- 0x80123884  returns 0.003f (ViD_S slot 6)
extern "C" float fn_80123884(char* self) {
    return 0.003f;
}

// ---- 0x8012388C  empty virtual (ViD_S slot 3)
extern "C" void fn_8012388C(char* self) {
}

// ---- 0x80123890  empty virtual (ViD_S slot 2)
extern "C" void fn_80123890(char* self) {
}

// ---- 0x80123894  ViD_S::~ViD_S() (deleting when flags > 0)
ViD_S::~ViD_S() {
    __dt__3ViDFv(this, 0);
}

// ---- 0x801238F0  ACT::f32_FindBlendTime(idx, t): blend time from the signal tracks of the ACT's EVE
inline char* FBT_Payload(char* o) { return *(char**)o; }
inline char* FBT_Q(char* o) { return *(char**)(o + 0x1AC); }
inline char* FBT_Tracks(char* o) { return *(char**)(FBT_Q(o) + 0x10); }
// NONMATCHING: 99.7% the frame number (fctiwz result) is loaded into r0 and copied; the target keeps it in r4 through the merge
// (10 variants tried: int/long/unsigned short temp, ternary, inline cast, autoperm)
float ACT::f32_FindBlendTime(unsigned long idx, float t) {
    char* o = *(char**)((char*)this + 0x30 + idx * 4);
    if ((*(unsigned long*)(FBT_Payload(o) + 8) & 2) == 0) {
        return 0.0f;
    }
    float f27 = 0.0f;
    if (*(unsigned long*)(*(char**)(FBT_Payload(o) + 0x10) + 4) == 0) {
        return (float)*(unsigned short*)*(char**)(FBT_Payload(o) + 0x10) / (float)*(unsigned char*)(FBT_Payload(o) + 0xc);
    }
    if ((*(unsigned long*)(FBT_Q(o) + 8) & 2) == 0) {
        return f27;
    }
    unsigned long off;
    char* elem;
    void* trk;
    unsigned long n, found;
    found = 0;
    n = 0;
    off = 0;
    while (n < *(unsigned long*)(FBT_Tracks(o) + 4) && found == 0) {
        elem = *(char**)(FBT_Tracks(o) + 8) + off;
        unsigned long key = *(unsigned long*)elem;
        if (key > 0xFE) {
            break;
        }
        trk = pt_FindSignalTrack__3EVEFRC23EVE_tt_ListSignalTracksUl(*(char**)(FBT_Payload(o) + 0x10), key);
        if (trk) {
            int iv;
            unsigned char fps = *(unsigned char*)(FBT_Payload(o) + 0xc);
            if (t > 0.0f) {
                iv = (int)(t * (float)fps + 0.5f - 0.0001f);
            } else {
                iv = (int)(0.0001f + (t * (float)fps - 0.5f));
            }
            unsigned long buf[6];
            if (b_GetSignalsAroundFrame__3EVEFRC18EVE_tt_SignalTrackUsR21EVE_tt_SignalInterval(elem, (unsigned short)iv, buf)) {
                f27 = fn_8019647C(FBT_Payload(o), trk, buf, t);
                found = 1;
            }
        }
        n = n + 1;
        off = off + 0x20;
    }
    if (found == 0) {
        f27 = (float)*(unsigned short*)*(char**)(FBT_Payload(o) + 0x10) / (float)*(unsigned char*)(FBT_Payload(o) + 0xc);
    }
    return f27;
}

// ---- 0x80123B60  registers 8 callbacks on lbl_804B2904, keys (u16 0x0A + N<<16)
struct MDF_Self { char pad[0xA]; unsigned short id; };
typedef void (*CbFn)();
struct MDF_Rec { CbFn fn; unsigned long val; unsigned long zero; };
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80025B18(void*, unsigned long, void*);
extern "C" char* fn_80123D2C(char* pc);
extern "C" void fn_80123E04();
extern "C" void fn_80123ED4();
extern "C" void fn_80123FA4();
extern "C" void fn_80124098();
extern "C" void fn_8012417C();
extern "C" void fn_801241C0();
extern "C" void fn_80124230();
extern char lbl_804B2904[0x28];

extern "C" void fn_80123B60(MDF_Self* self) {
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (CbFn)fn_80123D2C;
        unsigned long v = (unsigned long)self->id + 0x10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80123E04;
        unsigned long v = (unsigned long)self->id + 0x20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80123ED4;
        unsigned long v = (unsigned long)self->id + 0x30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80123FA4;
        unsigned long v = (unsigned long)self->id + 0x40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80124098;
        unsigned long v = (unsigned long)self->id + 0x50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_8012417C;
        unsigned long v = (unsigned long)self->id + 0x60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801241C0;
        unsigned long v = (unsigned long)self->id + 0x70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        MDF_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80124230;
        unsigned long v = (unsigned long)self->id + 0x80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}

// ---- 0x80123D2C  (VM native: push the value at cur+0xE0, returns pc + 4)
extern "C" char* fn_80123D2C(char* pc) {
    MDF_RESOLVE_PENDING();
    char* v;
    MDF_DEQUEUE(v);
    fn_8007E434(*(long*)(v + 0xE0));
    return pc + 4;
}
