// ViD LoadList (LyN): async/sync world-list loading driver, cancel, init, throttle, destroy/reinit passes,
// texture load pass and the MDF destructor. Packet D0545, main.dol 80074424-80076CDC (part of a larger TU).
#include "LyN/lyn.h"

class ViD;
struct ViD_ListRef { char* data; unsigned long stride; unsigned long max; unsigned long count; };
struct LOA_tt_Ref;
struct WOR;
struct K3D_S;
struct SLib;

extern char lbl_804A807C[0x100];                 // engine heap
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long type);
struct MEM_Heap_ { char p00[0x24]; unsigned long t24; };
extern "C" MEM_Heap_* fn_80007368(void* heap);
extern "C" void fn_80073E84(long flag);
extern "C" void memcpy(void* d, const void* s, unsigned long n);
extern "C" long __ptmf_cmpr(void* a, void* b);
extern "C" void __ptmf_scall();
extern char lbl_8044A4C4[];                      // ptmf constant (LoadList_ActionEnd)
extern void (ViD::*lbl_8042DF28)();              // ptmf constant (async callback, copied into cbA)
extern unsigned long lbl_8044A4D0[3];            // ptmf constant (v1 argument)
extern void (ViD::*lbl_8044A470[])();           // LoadList state table (ptmf stride 12)
extern unsigned long lbl_8054EA7C;
extern unsigned long lbl_8054EA84;
extern long (*lbl_8054DD98)();                   // pending-load poll callback
extern void (*lbl_8054DD9C)();                   // pending-load finish callback
void IO_JOystickStopRumble();

extern K3D_S* lbl_8054E178;                      // K3D render root
extern char* lbl_8054E004;                       // SLib instance (+0x9F4 loading flag)
extern unsigned long lbl_8054E180;               // loading-in-progress flag
extern unsigned long lbl_8054DC30;               // texture-load enable flag
extern char* lbl_8054DD80;                       // BIG handle
extern class ViD* lbl_8054DD84;                  // ViD engine instance

extern "C" void fn_8002C4E8(char* big, unsigned long id, long kind);
extern "C" void fn_8002C690(char* big);
extern "C" void fn_800312A4(unsigned long id, void* out, void* cb, unsigned long a, unsigned long b);
extern "C" void LOA_Resolve__FP3BIGUl(char* big, unsigned long a);
extern "C" void fn_8011C870();
extern "C" void fn_801E9DB8(char* slib, unsigned long a);
extern "C" void fn_801E9E34(char* slib, unsigned long a);
extern "C" long BIG_b_IsBinaryData__Fv();
extern "C" void fn_8027E3C4(K3D_S* k3d, char* big, long a, long b);
extern "C" void fn_8027E3CC(K3D_S* k3d, char* big);
extern "C" void fn_8027E3D4(K3D_S* k3d, char* big);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_80024C10(unsigned long h, long flag);
extern "C" void fn_80024CEC();
extern "C" long fn_80165678();
extern "C" void SCR2CPP_InitializeModels();
extern "C" void* fn_8017CB14(LOA_tt_Ref* r);
extern "C" void fn_80074A34(WOR** arr, unsigned long n, long flag);
extern "C" void fn_80074AF0(WOR** arr, unsigned long n, long flag);
extern unsigned long lbl_8054D170;
extern unsigned long lbl_8054D174;
extern "C" void LOA_Resolve__FP3BIGUl(char* big, unsigned long a);
extern "C" long BIG_b_IsBinaryData__Fv();
extern "C" void fn_8002C4E8(char* big, unsigned long id, long kind);
extern "C" void fn_8002C690(char* big);
extern "C" void fn_8039E710();
extern "C" void fn_8039E914();

struct K3D_S {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7();
    virtual void v8(long);                       // +0x28
    virtual void d9(); virtual void d10(); virtual void d11();
    virtual void v12();                          // +0x38
    void SetLoading(unsigned long v);
};

struct SLib {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7();
    virtual void v8(long, long);                 // +0x28
    void AfterLoading();
};

struct WOR {
    unsigned long id00;                          // +0x00 load id
    char p04[0x2C - 0x04];
    ViD_ListRef list2C;                          // +0x2C sub-object list
    void Destroy(unsigned long a, unsigned long b);
    static void AfterLoading();
    static void Reinit();
};

struct WOL_Base;
struct WOL {
    static void* p_Callback_LoadWorldList(LOA_tt_Ref* r);
};

// virtual slot i of an object is at vptr + 8 + 4*i (two header words before the first virtual)
class ViD {
public:
    virtual void v0();                           // +0x08
    virtual void v1(void* ptmf, unsigned long a, unsigned long b, void* c);   // +0x0C
    virtual void v2();                           // +0x10
    virtual void v3();                           // +0x14
    virtual void v4();                           // +0x18
    virtual void v5();                           // +0x1C
    virtual void v6();                           // +0x20
    virtual long v7(long);                       // +0x24
    virtual void v8(long);                       // +0x28
    char p04[0x0C];
    unsigned long n10;                           // +0x10
    unsigned long n14;                           // +0x14
    WOR* arr18[0x800];                           // +0x18, ends at +0x2018
    unsigned long n2018;                         // +0x2018
    char p201C[0x2020 - 0x201C];
    unsigned long n2020;                         // +0x2020
    unsigned long f2024;                         // +0x2024
    WOL_Base* p2028;                             // +0x2028
    unsigned long n202C;                         // +0x202C
    WOL_Base* p2030;                             // +0x2030
    unsigned long n2034;                         // +0x2034
    char p2038[0x203C - 0x2038];
    unsigned long f203C;                         // +0x203C
    char p2040[0x2048 - 0x2040];
    unsigned long state2048;                     // +0x2048
    void (ViD::*cbA)();                          // +0x204C, 12-byte member function pointer
    float f2058;                                 // +0x2058 throttle
    unsigned long f205C;                         // +0x205C
    unsigned long idArr2060[0x800];              // +0x2060, count at +0x4060
    unsigned long cnt4060;                       // +0x4060
    WOL_Base* p4064;                             // +0x4064 (WOL_Base list)
    unsigned long n4068;                         // +0x4068
    unsigned long f406C;                         // +0x406C
    char* p4070;                                 // +0x4070
    char p4074[0x4094 - 0x4074];
    WOR** p4094;                                 // +0x4094
    short* p4098;                                // +0x4098 (signed halfword indices)
    unsigned long n409C;                         // +0x409C
    WOR** p40A0;                                 // +0x40A0
    unsigned long n40A4;                         // +0x40A4
    unsigned long f40A8;                         // +0x40A8

    void LoadList_Thread();
    void LoadList_SwitchContext();
    void LoadList_AsyncPost();
    void* b_LoadList_Preload(unsigned long id, WOL_Base** out);
    long b_LoadList_Prepare(unsigned long a, unsigned long* b, unsigned long c);
    void LoadList_End(unsigned long a, unsigned long b);
    long b_LoadList_HasAsync();
    void LoadList_Cancel(unsigned long a);
    void LoadList_DoDestroyWorlds();
    static void LoadList_Do();
    void LoadList_DoReinit();
    static void LoadTextures(WOR** arr, unsigned long n);
    void LoadList_Init(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                       unsigned long* e, unsigned long f, void* (*cb)(LOA_tt_Ref*));
    long b_LoadGeneric(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                       unsigned long* e, unsigned long f, void* (*cb)(LOA_tt_Ref*));
    long b_LoadList(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                    unsigned long* e, unsigned long f);
    long b_LoadGroup(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                     unsigned long* e, unsigned long f);
    float f32_LoadList_SetThrottle(float v);
};

// ---- 0x80074424 LoadList_Thread (async worker: runs the state machine of the load) ----
// NONMATCHING: 90.8% register allocation of the state-table copies and frame of the async worker
void ViD::LoadList_Thread() {
    void (ViD::* const* tbl)() = lbl_8044A470;
    b_LoadList_Preload(n4068, &p4064);
    if (n202C != 0) {
        b_LoadList_Preload(n202C, &p2028);
    }
    if (n2034 != 0) {
        b_LoadList_Preload(n2034, &p2030);
    }
    cbA = tbl[4];
    LoadList_SwitchContext();
    while (state2048 != 2) {
        v5();
    }
    lbl_8054DD84->LoadList_DoDestroyWorlds();
    cbA = tbl[5];
    LoadList_SwitchContext();
    while (state2048 != 2) {
        v5();
    }
    LoadList_Do();
    lbl_8054DD84->LoadList_DoReinit();
    LoadTextures(&arr18[n10], cnt4060);
    lbl_8054E178->v12();
    fn_80074A34(&arr18[n10], cnt4060, 0);
    fn_80074AF0(&arr18[n10], cnt4060, 0);
    fn_8039E710();
    fn_8039E914();
    ((SLib*)lbl_8054E004)->AfterLoading();
    cbA = tbl[6];
    LoadList_SwitchContext();
}

// ---- 0x800745CC LoadList_AsyncPost ----
void ViD::LoadList_AsyncPost() {
    if (state2048 == 1) {
        (this->*cbA)();
    } else {
        v4();
    }
}

// ---- 0x80074614 f32_LoadList_SetThrottle ----
float ViD::f32_LoadList_SetThrottle(float v) {
    float old = f2058;
    f2058 = v;
    return old;
}

// ---- 0x80074624 fn_80074624 ----
extern "C" void fn_80074624(ViD* self, unsigned long v) { self->f205C = v; }

// ---- 0x8007462C b_LoadList_HasAsync ----
long ViD::b_LoadList_HasAsync() {
    if (n2018 == 0) {
        return 0;
    }
    return __ptmf_cmpr(&cbA, lbl_8044A4C4) ? 1 : 2;
}

// ---- 0x80074678 LoadList_Cancel ----
void ViD::LoadList_Cancel(unsigned long a) {
    f203C = 1;
    lbl_8054E180 = 1;
    lbl_8054E178->SetLoading(0);
    *(unsigned long*)(lbl_8054E004 + 0x9F4) = 1;
    if (a == 0) {
        do {
            LoadList_AsyncPost();
        } while (b_LoadList_HasAsync() != 0);
    }
}

// ---- 0x800746E4 LoadList_DoDestroyWorlds ----
void ViD::LoadList_DoDestroyWorlds() {
    for (unsigned long i = 0; i < n40A4; i++) {
        v7(0);
        p40A0[i]->Destroy(1, 1);
        p40A0[i] = 0;
    }
    n40A4 = 0;
}

// ---- 0x8007476C LoadList_Do ----
void ViD::LoadList_Do() {
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < lbl_8054DD84->cnt4060) {
        unsigned long idx = lbl_8054DD84->n14;
        lbl_8054DD84->arr18[idx] = 0;
        if (lbl_8054DD84->f203C == 0 && lbl_8054DD84->idArr2060[i] != 0) {
            fn_8002C4E8(lbl_8054DD80, lbl_8054DD84->idArr2060[i], 1);
            fn_800312A4(lbl_8054DD84->idArr2060[i], &lbl_8054DD84->arr18[idx], (void*)fn_8011C870, 0, 0);
            LOA_Resolve__FP3BIGUl(lbl_8054DD80, 0);
            fn_8002C690(lbl_8054DD80);
            if (lbl_8054DD84->arr18[idx] == 0) {
                char buf[0x800];
                fn_800068C0(buf);
            }
        }
        i++;
        off += 4;
        lbl_8054DD84->n14 = lbl_8054DD84->n14 + 1;
    }
}

// ---- 0x80074864 LoadList_DoReinit ----
// NONMATCHING: 99.7% register allocation in the reinit loops
void ViD::LoadList_DoReinit() {
    for (unsigned long i = n10; i < n14; i++) {
        if (lbl_8054DD84->f203C == 0 && arr18[i] != 0) {
            WOR::AfterLoading();
        }
    }
    for (unsigned long j = 0; j < n409C; j++) {
        arr18[n10 + p4098[j]] = p4094[j];
    }
    for (unsigned long i = n10; i < n14; i++) {
        if (lbl_8054DD84->f203C == 0 && arr18[i] != 0) {
            WOR::Reinit();
        }
    }
    if (fn_80165678() != 0) {
        SCR2CPP_InitializeModels();
    }
}

// ---- 0x80074970 LoadTextures ----
void ViD::LoadTextures(WOR** arr, unsigned long n) {
    if (lbl_8054DC30 != 0) {
        for (unsigned long i = 0; i < n; i++) {
            WOR* w = arr[i];
            if (w != 0) {
                if (lbl_8054DD84->f203C != 0) {
                    break;
                }
                fn_8002C4E8(lbl_8054DD80, w->id00, 2);
                if (BIG_b_IsBinaryData__Fv() != 0) {
                    fn_8027E3CC(lbl_8054E178, lbl_8054DD80);
                }
                fn_8002C690(lbl_8054DD80);
            }
        }
        fn_8027E3D4(lbl_8054E178, lbl_8054DD80);
        return;
    }
    fn_8027E3C4(lbl_8054E178, lbl_8054DD80, 0, 0);
}

// ---- 0x80074A34 fn_80074A34 (SLib pass over a world list) ----
extern "C" void fn_80074A34(WOR** arr, unsigned long n, long flag) {
    if (lbl_8054DC30 != 0) {
        for (unsigned long i = 0; i < n; i++) {
            WOR* w = arr[i];
            if (w != 0) {
                if (lbl_8054DD84->f203C != 0) {
                    break;
                }
                fn_8002C4E8(lbl_8054DD80, w->id00, 3);
                if (BIG_b_IsBinaryData__Fv() != 0) {
                    fn_801E9E34(lbl_8054E004, flag);
                }
                fn_8002C690(lbl_8054DD80);
            }
        }
    } else {
        fn_801E9DB8(lbl_8054E004, flag);
    }
    ((SLib*)lbl_8054E004)->AfterLoading();
}

// ---- 0x80074AF0 fn_80074AF0 (TXT language-data pass over a world list) ----
struct TXT {
    long TXT_LoadLangData(unsigned long lang);
    void TXT_LoadLangData2(unsigned long lang);
    void TXT_AfterLoadingLangData();
    static void ForceCurrentLang(unsigned long lang);
};
extern "C" void fn_80025028(void* list);
extern "C" int fn_80025094(void* list, unsigned long stride, unsigned long max, long flag);
extern "C" void fn_80025044(void* list, long idx);
extern "C" void fn_80025120(void* list);
extern "C" void fn_80025170(void* list);
extern "C" void fn_80025230(void* list, void* elem);
extern "C" long fn_8002CCDC(long** dst, long a, long b, long c);
extern "C" long fn_8002BE14();
extern "C" void fn_8002C82C(long t);
extern "C" void* fn_8003101C(char* big, void* sp18, unsigned long* sp14, long a, long b, long c);
extern "C" void* memset(void* p, int c, unsigned long n);
// NONMATCHING: 85.6% stack frame layout of the locals and one extra instruction in the TXT loop
extern "C" void fn_80074AF0(WOR** arr, unsigned long n, long flag) {
    unsigned long lang;
    ViD_ListRef sp30;
    unsigned long sp18[6];
    unsigned long sp14;
    long sp10;
    long spC;
    long* p8;
    sp14 = 0;

    fn_80025028(&sp30);
    lbl_8054D170 = lbl_8054D174;
    fn_80025094(&sp30, 4, 5, 0);
    for (unsigned long k = 0; k < n; k++) {
        WOR* w = arr[k];
        if (w != 0) {
            bool clear = lbl_8054DD84->f203C != 0;
            if (!clear) {
                unsigned long before = sp30.count;
                for (unsigned long j = 0; j < w->list2C.count; j++) {
                    sp10 = *(long*)(w->list2C.data + j * w->list2C.stride);
                    if (sp10 != 0) {
                        fn_80025230(&sp30, &sp10);
                    }
                }
                if (before != sp30.count) {
                    void* table = 0;
                    fn_8002C4E8(lbl_8054DD80, w->id00, 4);
                    if (BIG_b_IsBinaryData__Fv() != 0) {
                        memset(sp18, 0, 0x18);
                        sp18[1] = w->id00;
                        table = fn_8003101C(lbl_8054DD80, sp18, &sp14, 1, 0, -1);
                    }
                    fn_8002C690(lbl_8054DD80);
                    lbl_8054D170 = lbl_8054D174;
                    lang = lbl_8054D174;
                    unsigned long r27 = lang;
                    if (table != 0) {
                        r27 = 0;
                        for (unsigned long q = 0; q < sp14; q++) {
                            char* e = (char*)table + q * 0xC;
                            if (*(long*)e == 0 || lbl_8054D174 != *(unsigned long*)(e + 8)) {
                                r27++;
                            } else {
                                break;
                            }
                        }
                    }
                    TXT::ForceCurrentLang(lang);
                    if (table == 0 || r27 < sp14) {
                        unsigned long r20 = before;
                        bool any = false;
                        for (; r20 < sp30.count; r20++) {
                            if (((TXT*)*(void**)(sp30.data + r20 * sp30.stride))->TXT_LoadLangData(lang) != 0) {
                                any = true;
                            }
                        }
                        if (any) {
                            if (table != 0) {
                                fn_8002C4E8(lbl_8054DD80, *(unsigned long*)((char*)table + r27 * 0xC), 6);
                            }
                            if (BIG_b_IsBinaryData__Fv() != 0) {
                                p8 = &spC;
                                spC = fn_8002CCDC(&p8, 2, 0, 0);
                                long t27 = fn_8002BE14();
                                LOA_Resolve__FP3BIGUl(lbl_8054DD80, 0);
                                spC = spC - (fn_8002BE14() - t27);
                                fn_8002C82C(spC);
                            } else {
                                LOA_Resolve__FP3BIGUl(lbl_8054DD80, 0);
                            }
                            for (; before < sp30.count; before++) {
                                ((TXT*)*(void**)(sp30.data + before * sp30.stride))->TXT_LoadLangData2(lang);
                            }
                            fn_8002C690(lbl_8054DD80);
                        }
                    }
                    sp14 = 0;
                    clear = true;
                }
            }
            if (clear) {
                fn_80025170(&w->list2C);
            }
        }
    }
    for (unsigned long r20 = 0; r20 < sp30.count; r20++) {
        ((TXT*)*(void**)(sp30.data + r20 * sp30.stride))->TXT_AfterLoadingLangData();
    }
    fn_80025120(&sp30);
    lbl_8054D170 = lbl_8054D174;
    fn_80025044(&sp30, -1);
}

// ---- 0x80074E04 LoadList_Init ----
// NONMATCHING: 98.2% register allocation (this pointer in r28, not r27) and heap-size scheduling
void ViD::LoadList_Init(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                        unsigned long* e, unsigned long f, void* (*cb)(LOA_tt_Ref*)) {
    n4068 = a;
    n202C = c;
    n2034 = d;
    n2018 = b;
    n2020 = (unsigned long)cb;
    if (b == 0) {
        fn_80073E84(1);
    }
    f406C = f;
    unsigned long sz = f * 4;
    p4070 = (char*)fn_800400DC(lbl_804A807C, sz, fn_80007368(lbl_804A807C)->t24);
    memcpy(p4070, e, f406C * 4);
    sz = n10 * 4;
    p40A0 = (WOR**)fn_800400DC(lbl_804A807C, sz, fn_80007368(lbl_804A807C)->t24);
    n40A4 = 0;
    sz = n10 * 4;
    p4094 = (WOR**)fn_800400DC(lbl_804A807C, sz, fn_80007368(lbl_804A807C)->t24);
    n409C = 0;
    p4098 = 0;
    *(unsigned long*)((char*)this + 0x2038) = 0;
    f203C = 0;
    f2024 = 0;
    f40A8 = f205C;
    *(unsigned long*)(lbl_8054E004 + 0x9F4) = 0;
    lbl_8054E180 = 0;
    lbl_8054E178->SetLoading(1);
}

// ---- 0x80074F14 fn_80074F14 (LoadList exit: frees the list buffers) ----
// NONMATCHING: 99.8% register allocation of the free sequence
extern "C" void fn_80074F14(ViD* self, long flag) {
    fn_800403C4(lbl_804A807C, self->p4070);
    self->f406C = 0;
    self->p4070 = 0;
    fn_800403C4(lbl_804A807C, self->p40A0);
    self->n40A4 = 0;
    fn_800403C4(lbl_804A807C, self->p4094);
    if (self->n409C != 0) {
        fn_800403C4(lbl_804A807C, self->p4098);
    }
    self->n409C = 0;
    if (self->f2024 != 0) {
        fn_80024CEC();
        fn_80024C10(self->f2024, 1);
        self->f2024 = 0;
    }
    if (self->f203C != 0) {
        *(unsigned long*)(lbl_8054E004 + 0x9F4) = 0;
        lbl_8054E180 = 0;
    }
    lbl_8054E178->SetLoading(0);
}

// ---- 0x80074FDC b_LoadGeneric ----
// NONMATCHING: 97.0% ptmf copy scheduling; the target's always-true lang/ready test (cmp/li chain) is not reproduced
long ViD::b_LoadGeneric(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                        unsigned long* e, unsigned long f, void* (*cb)(LOA_tt_Ref*)) {
    long r30 = 0;
    if (b_LoadList_HasAsync() != 0) {
        return 0;
    }
    if (lbl_8054EA7C != 0 || lbl_8054EA84 != 0) {
        return 0;
    }
    long ok = 1;
    if (c != 0) {
        ok = 1;
    }
    if (d != 0) {
        ok = ok != 0;
    }
    if (ok != 0) {
        LoadList_Init(a, b, c, d, e, f, cb);
        if (b == 0) {
            IO_JOystickStopRumble();
            if (b_LoadList_Preload(n4068, &p4064) != 0 && b_LoadList_Prepare(b, e, f) != 0) {
                lbl_8054E178->v8(1);
                LoadList_Do();
                LoadList_End(0, 0);
                r30 = 1;
            }
            fn_80074F14(this, r30);
        } else {
            if (f40A8 != 0) {
                ((SLib*)lbl_8054E004)->v8(4, 0);
            }
            cbA = lbl_8042DF28;
            state2048 = 2;
            unsigned long sp8[3];
            sp8[0] = lbl_8044A4D0[0];
            sp8[1] = lbl_8044A4D0[1];
            sp8[2] = lbl_8044A4D0[2];
            v1(sp8, lbl_8044A4D0[1], lbl_8044A4D0[0], lbl_8044A4D0);
            v4();
            r30 = 1;
        }
        if (lbl_8054DD98 != 0) {
            do {
            } while (lbl_8054DD98() != 0);
            lbl_8054DD9C();
            lbl_8054DD98 = 0;
            lbl_8054DD9C = 0;
        }
    }
    if (lbl_8054DD98 != 0) {
        do {
        } while (lbl_8054DD98() != 0);
        lbl_8054DD9C();
        lbl_8054DD98 = 0;
        lbl_8054DD9C = 0;
    }
    return r30;
}

// ---- 0x80075240 b_LoadList / 0x8007524C b_LoadGroup (tail calls into b_LoadGeneric) ----
long ViD::b_LoadList(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                     unsigned long* e, unsigned long f) {
    return b_LoadGeneric(a, b, c, d, e, f, WOL::p_Callback_LoadWorldList);
}

long ViD::b_LoadGroup(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                      unsigned long* e, unsigned long f) {
    return b_LoadGeneric(a, b, c, d, e, f, fn_8017CB14);
}

// ---- 0x80076B78 fn_80076B78 (heap allocation with the type taken from the current heap record) ----
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_80076B78(unsigned long size) {
    unsigned long* t = fn_802CC540(0);
    char* h = lbl_804A807C;
    unsigned long idx = t != 0 ? t[*(unsigned long*)(h + 0x388)] : 0;
    return fn_800400DC(h, size, *(unsigned long*)(h + idx * 0x2C + 0x3C));
}

// ---- 0x80076BE4 fn_80076BE4 (empty) ----
extern "C" void fn_80076BE4() {}

// ---- 0x80076BE8 MDF destructor (deleting form) ----
struct MDF {
    char pad0000[0x14];
    unsigned long ref14;
    ~MDF();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};
MDF::~MDF() {}

// ---- 0x80076C38 fn_80076C38 (insert into a sorted list of refs keyed by fn_80076CDC(u16)->+0x1C) ----
extern "C" void* fn_80076CDC(unsigned short id);
extern "C" void fn_80025368(void* list, unsigned long idx, void* elem);
// NONMATCHING: 98.9% register allocation of key/index
extern "C" void fn_80076C38(void* unused, ViD_ListRef* list, void* ref) {
    void* sp8 = ref;
    unsigned long n = list->count;
    unsigned long key = *(unsigned long*)((char*)fn_80076CDC(*(unsigned short*)((char*)ref + 0xA)) + 0x1C);
    unsigned long i = 0;
    while (i < n) {
        void* e = *(void**)(list->data + i * list->stride);
        if (e != 0 && key < *(unsigned long*)((char*)fn_80076CDC(*(unsigned short*)((char*)e + 0xA)) + 0x1C)) {
            break;
        }
        i++;
    }
    if (i == n) {
        fn_80025230(list, &sp8);
    } else {
        fn_80025368(list, i, &sp8);
    }
}
