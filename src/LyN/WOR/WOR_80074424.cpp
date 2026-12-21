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
extern "C" long fn_80024CEC(unsigned long h);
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
extern "C" void* fn_8039E710();
extern "C" void fn_8039E914(void* mgr);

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
    void AfterLoading();
    void Reinit();
};

struct WOL_Base;
struct WOL {
    static void* p_Callback_LoadWorldList(LOA_tt_Ref* r);
};

// virtual slot i of an object is at vptr + 8 + 4*i (two header words before the first virtual)
class ViD {
public:
    virtual void v0();                           // +0x08
    virtual void v1(void (ViD::*f)());           // +0x0C start the async worker f (ptmf passed by value)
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
    void LoadList_ActionPrepare();
    void LoadList_ActionEnd();
    void LoadList_MemoryDefragmentation();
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
// NONMATCHING: 99.3% logic verified. Only the pool offsets differ: the three member-function-pointer constants are compiler-pooled data
// (lbl_8044A470 + 0x30 / 0x3C / 0x48 in the target, after the constants of the TU's earlier functions in
// WOR_80072B30.cpp); here they start at +0x0. Exact once both files are one translation unit.
#pragma pool_data on
void ViD::LoadList_Thread() {
    b_LoadList_Preload(n4068, &p4064);
    if (n202C != 0) {
        b_LoadList_Preload(n202C, &p2028);
    }
    if (n2034 != 0) {
        b_LoadList_Preload(n2034, &p2030);
    }
    cbA = &ViD::LoadList_ActionPrepare;
    LoadList_SwitchContext();
    while (state2048 != 2) {
        v5();
    }
    lbl_8054DD84->LoadList_DoDestroyWorlds();
    cbA = &ViD::LoadList_MemoryDefragmentation;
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
    fn_8039E914(fn_8039E710());
    ((SLib*)lbl_8054E004)->AfterLoading();
    cbA = &ViD::LoadList_ActionEnd;
    LoadList_SwitchContext();
}
#pragma pool_data reset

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
void ViD::LoadList_DoReinit() {
    for (unsigned long i = n10; i < n14; i++) {
        if (lbl_8054DD84->f203C == 0 && arr18[i] != 0) {
            arr18[i]->AfterLoading();
        }
    }
    for (unsigned long j = 0; j < n409C; j++) {
        arr18[n10 + p4098[j]] = p4094[j];
    }
    for (unsigned long i = n10; i < n14; i++) {
        if (lbl_8054DD84->f203C == 0 && arr18[i] != 0) {
            arr18[i]->Reinit();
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
// NONMATCHING: 98.1% register allocation only (target keeps the current-language load in r3 and copies it to lang/r27; table/lang swapped, loop counters)
// The list at sp30 is the 0x14-byte list record that fn_80025028 clears (data, stride, max, count, +0x10), which gives the 0x80 frame.
extern "C" void fn_80074AF0(WOR** arr, unsigned long n, long flag) {
    void* table;
    unsigned long lang;
    unsigned long r27;
    struct ViD_List5 : ViD_ListRef { unsigned long f10; } sp30;
    unsigned long sp18[6];
    unsigned long sp14;
    long sp10;
    long spC;
    long* p8;

    fn_80025028(&sp30);
    sp14 = 0;
    table = 0;
    lbl_8054D170 = lbl_8054D174;
    fn_80025094(&sp30, 4, 5, 0);
    for (unsigned long k = 0; k < n; k++) {
        if (arr[k] != 0) {
            if (lbl_8054DD84->f203C == 0) {
                unsigned long before = sp30.count;
                for (unsigned long j = 0; j < arr[k]->list2C.count; j++) {
                    sp10 = *(long*)(arr[k]->list2C.data + j * arr[k]->list2C.stride);
                    if (sp10 != 0) {
                        fn_80025230(&sp30, &sp10);
                    }
                }
                if (before == sp30.count) {
                    continue;
                }
                {
                    fn_8002C4E8(lbl_8054DD80, arr[k]->id00, 4);
                    if (BIG_b_IsBinaryData__Fv() != 0) {
                        memset(sp18, 0, 0x18);
                        sp18[1] = arr[k]->id00;
                        table = fn_8003101C(lbl_8054DD80, sp18, &sp14, 1, 0, -1);
                    }
                    fn_8002C690(lbl_8054DD80);
                    lbl_8054D170 = lbl_8054D174;
                    lang = lbl_8054D174;
                    r27 = lang;
                    if (table != 0) {
                        r27 = 0;
                        for (unsigned long q = 0; q < sp14; q++) {
                            char* e = (char*)table + q * 0xC;
                            if (*(long*)e == 0 || lang != *(unsigned long*)(e + 8)) {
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
                    table = 0;
                    sp14 = 0;
                }
            }
            fn_80025170(&arr[k]->list2C);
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
        fn_80024CEC(self->f2024);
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
// NONMATCHING: 97.5% logic verified. The target's always-true ready test keeps its branches (cmpwi/li/beq/li chain); `ok = ok && ok`
// reproduces it (99.7%, rest = __ptmf_null label name) but is a no-op device, so the plain form is kept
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
            cbA = 0;                             // null ptmf (__ptmf_null, lbl_8042DF28 in the target)
            state2048 = 2;
            v1(&ViD::LoadList_Thread);           // ptmf constant lbl_8044A4D0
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

// ---- 0x80075258 fn_80075258 (registers the script modifier table: ViD_go_Modifiers, 51 entries) ----
struct ViD_GoDesc { unsigned long key; void* p04; void* p08; void* p0C; void* p10; void* p14;
                    void* obj; unsigned long f1C; long kind; long f24; unsigned long size; };
struct ViD_Mod { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
                 virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
                 virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); };
extern ViD_ListRef ViD_go_Modifiers;
extern "C" void fn_800258C0(void* p, unsigned long size, unsigned long count, unsigned long zero);
extern "C" void fn_80025B18(void* tbl, unsigned long key, void* ent);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" void* __ct__2GZFv(void* p);
extern "C" void* __ct__2LGFv(void* p);
extern "C" void* __ct__2SPFv(void* p);
extern "C" void* __ct__2VPFv(void* p);
extern "C" void* __ct__3AFXFv(void* p);
extern "C" void* __ct__3ANIFv(void* p);
extern "C" void* __ct__3COBFv(void* p);
extern "C" void* __ct__3CONFv(void* p);
extern "C" void* __ct__3DSTFv(void* p);
extern "C" void* __ct__3EFFFv(void* p);
extern "C" void* __ct__3GBVFv(void* p);
extern "C" void* __ct__3GRPFv(void* p);
extern "C" void* __ct__3LIGFv(void* p);
extern "C" void* __ct__3LIPFv(void* p);
extern "C" void* __ct__3LRPFv(void* p);
extern "C" void* __ct__3NETFv(void* p);
extern "C" void* __ct__3NOXFv(void* p);
extern "C" void* __ct__3OCCFv(void* p);
extern "C" void* __ct__3PARFv(void* p);
extern "C" void* __ct__3PNPFv(void* p);
extern "C" void* __ct__3SCRFv(void* p);
extern "C" void* __ct__3SDPFv(void* p);
extern "C" void* __ct__3SNFFv(void* p);
extern "C" void* __ct__3SNKFv(void* p);
extern "C" void* __ct__3TRGFv(void* p);
extern "C" void* __ct__3TXTFv(void* p);
extern "C" void* __ct__3VEGFv(void* p);
extern "C" void* __ct__3VIFFv(void* p);
extern "C" void* __ct__3WRGFv(void* p);
extern "C" void* __ct__3ZDEFv(void* p);
extern "C" void* __ct__4MSSGFv(void* p);
extern "C" void* fn_80087698(void* p);
extern "C" void* fn_80098EC8(void* p);
extern "C" void* fn_800A5D88(void* p);
extern "C" void* fn_800ADFE0(void* p);
extern "C" void* fn_800B0494(void* p);
extern "C" void* fn_800B5B70(void* p);
extern "C" void* fn_800BA918(void* p);
extern "C" void* fn_800F851C(void* p);
extern "C" void* fn_80104C38(void* p);
extern "C" void* fn_80120F20(void* p);
extern "C" void* fn_80138FF8(void* p);
extern "C" void* fn_8015EE78(void* p);
extern "C" void* fn_80161994(void* p);
extern "C" void* fn_8016EDA8(void* p);
extern "C" void* fn_80172654(void* p);
extern "C" void* fn_801755C8(void* p);
extern "C" void* fn_8017C20C(void* p);
extern "C" void* fn_801801E4(void* p);
extern "C" void* fn_801AB2A0(void* p);
extern "C" void* fn_801ABD50(void* p);
// The long type-name strings are real literals, pooled into one .rodata block (pool_data on around this function only):
// the unit reaches them all through one base register (lbl_804266F0), incl. the offset-0 `addi r7,r31,0`.
#pragma push
#pragma pool_data on
extern "C" void fn_80075258() {
    fn_800258C0(&ViD_go_Modifiers, 0x2c, 0x64, 1);
    { // 0: __ct__3SCRFv
        ViD_GoDesc d;
        void* p;
        d.key = 0;
        d.p04 = (void*)"ViD_ENGTYPE_SCRipt";
        d.p08 = (void*)"SCR";
        d.p0C = (void*)"Script";
        d.p10 = (void*)".ins";
        d.p14 = (void*)"!!!";
        p = fn_80076B78(384);
        if (p) p = __ct__3SCRFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 13; d.size = 384;
        fn_80025B18(&ViD_go_Modifiers, 0, &d);
    }
    { // 1: __ct__3DSTFv
        ViD_GoDesc d;
        void* p;
        d.key = 1;
        d.p04 = (void*)"ViD_ENGTYPE_DesignStrucT";
        d.p08 = (void*)"DST";
        d.p0C = (void*)"Design Struct";
        d.p10 = (void*)".dst";
        d.p14 = (void*)"Data";
        p = fn_80076B78(172);
        if (p) p = __ct__3DSTFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 172;
        fn_80025B18(&ViD_go_Modifiers, 1, &d);
    }
    { // 2: __ct__4MSSGFv
        ViD_GoDesc d;
        void* p;
        d.key = 2;
        d.p04 = (void*)"ViD_ENGTYPE_MeSSaGe";
        d.p08 = (void*)"MSSG";
        d.p0C = (void*)"Message";
        d.p10 = (void*)".msg";
        d.p14 = (void*)"Data";
        p = fn_80076B78(72);
        if (p) p = __ct__4MSSGFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 8; d.size = 72;
        fn_80025B18(&ViD_go_Modifiers, 2, &d);
    }
    { // 3: fn_80104C38
        ViD_GoDesc d;
        void* p;
        d.key = 3;
        d.p04 = (void*)"ViD_ENGTYPE_VISual";
        d.p08 = (void*)"VIS";
        d.p0C = (void*)"Visual";
        d.p10 = (void*)".vii";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(432);
        if (p) p = fn_80104C38(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 432;
        fn_80025B18(&ViD_go_Modifiers, 3, &d);
    }
    { // 4: __ct__3GRPFv
        ViD_GoDesc d;
        void* p;
        d.key = 4;
        d.p04 = (void*)"ViD_ENGTYPE_GRouP";
        d.p08 = (void*)"GRP";
        d.p0C = (void*)"Group";
        d.p10 = (void*)".igr";
        d.p14 = (void*)"Data";
        p = fn_80076B78(60);
        if (p) p = __ct__3GRPFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 60;
        fn_80025B18(&ViD_go_Modifiers, 4, &d);
    }
    { // 5: __ct__3NETFv
        ViD_GoDesc d;
        void* p;
        d.key = 5;
        d.p04 = (void*)"ViD_ENGTYPE_NETwork";
        d.p08 = (void*)"NET";
        d.p0C = (void*)"Network";
        d.p10 = (void*)".net";
        d.p14 = (void*)"Data";
        p = fn_80076B78(128);
        if (p) p = __ct__3NETFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 8; d.size = 128;
        fn_80025B18(&ViD_go_Modifiers, 5, &d);
    }
    { // 6: fn_800F851C
        ViD_GoDesc d;
        void* p;
        d.key = 6;
        d.p04 = (void*)"ViD_ENGTYPE_SKeLeton";
        d.p08 = (void*)"SKL";
        d.p0C = (void*)"Skeleton";
        d.p10 = (void*)".skl";
        d.p14 = (void*)"Animation";
        p = fn_80076B78(160);
        if (p) p = fn_800F851C(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 13; d.size = 160;
        fn_80025B18(&ViD_go_Modifiers, 6, &d);
    }
    { // 7: fn_80098EC8
        ViD_GoDesc d;
        void* p;
        d.key = 7;
        d.p04 = (void*)"ViD_ENGTYPE_TBL";
        d.p08 = (void*)"TBO";
        d.p0C = (void*)"Object Table";
        d.p10 = (void*)".tbl";
        d.p14 = (void*)"Animation";
        p = fn_80076B78(52);
        if (p) p = fn_80098EC8(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 13; d.size = 52;
        fn_80025B18(&ViD_go_Modifiers, 7, &d);
    }
    { // 8: __ct__3TXTFv
        ViD_GoDesc d;
        void* p;
        d.key = 8;
        d.p04 = (void*)"ViD_ENGTYPE_TeXTs";
        d.p08 = (void*)"TXT";
        d.p0C = (void*)"Text List";
        d.p10 = (void*)".txt";
        d.p14 = (void*)"Data";
        p = fn_80076B78(104);
        if (p) p = __ct__3TXTFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 1; d.size = 104;
        fn_80025B18(&ViD_go_Modifiers, 8, &d);
    }
    { // 9: __ct__3LIGFv
        ViD_GoDesc d;
        void* p;
        d.key = 9;
        d.p04 = (void*)"ViD_ENGTYPE_LIGht";
        d.p08 = (void*)"LIG";
        d.p0C = (void*)"Light";
        d.p10 = (void*)".lig";
        d.p14 = (void*)"Gfx";
        p = fn_80076B78(256);
        if (p) p = __ct__3LIGFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 256;
        fn_80025B18(&ViD_go_Modifiers, 9, &d);
    }
    { // 10: __ct__3PARFv
        ViD_GoDesc d;
        void* p;
        d.key = 10;
        d.p04 = (void*)"ViD_ENGTYPE_PARticule";
        d.p08 = (void*)"PAR";
        d.p0C = (void*)"Particles";
        d.p10 = (void*)".par";
        d.p14 = (void*)"Gfx";
        p = fn_80076B78(580);
        if (p) p = __ct__3PARFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 580;
        fn_80025B18(&ViD_go_Modifiers, 10, &d);
    }
    { // 11: fn_80161994
        ViD_GoDesc d;
        void* p;
        d.key = 11;
        d.p04 = (void*)"ViD_ENGTYPE_Flexi";
        d.p08 = (void*)"Flexi";
        d.p0C = (void*)"Flexi";
        d.p10 = (void*)".tsr";
        d.p14 = (void*)"Physic";
        p = fn_80076B78(48);
        if (p) p = fn_80161994(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 48;
        fn_80025B18(&ViD_go_Modifiers, 11, &d);
    }
    { // 12: fn_800B5B70
        ViD_GoDesc d;
        void* p;
        d.key = 12;
        d.p04 = (void*)"ViD_ENGTYPE_IK3";
        d.p08 = (void*)"IK3";
        d.p0C = (void*)"IK 3 Points";
        d.p10 = (void*)".ik3";
        d.p14 = (void*)"Physic";
        p = fn_80076B78(44);
        if (p) p = fn_800B5B70(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 44;
        fn_80025B18(&ViD_go_Modifiers, 12, &d);
    }
    { // 13: fn_800ADFE0
        ViD_GoDesc d;
        void* p;
        d.key = 13;
        d.p04 = (void*)"ViD_ENGTYPE_EVEnts";
        d.p08 = (void*)"EVE";
        d.p0C = (void*)"Events";
        d.p10 = (void*)".eve";
        d.p14 = (void*)"Animation";
        p = fn_80076B78(92);
        if (p) p = fn_800ADFE0(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 92;
        fn_80025B18(&ViD_go_Modifiers, 13, &d);
    }
    { // 14: __ct__3ANIFv
        ViD_GoDesc d;
        void* p;
        d.key = 14;
        d.p04 = (void*)"ViD_ENGTYPE_ANImation";
        d.p08 = (void*)"ANI";
        d.p0C = (void*)"Animation";
        d.p10 = (void*)".ani";
        d.p14 = (void*)"Animation";
        p = fn_80076B78(468);
        if (p) p = __ct__3ANIFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 468;
        fn_80025B18(&ViD_go_Modifiers, 14, &d);
    }
    { // 15: fn_80087698
        ViD_GoDesc d;
        void* p;
        d.key = 15;
        d.p04 = (void*)"ViD_ENGTYPE_ACTions";
        d.p08 = (void*)"ACT";
        d.p0C = (void*)"Actions";
        d.p10 = (void*)".aci";
        d.p14 = (void*)"Animation";
        p = fn_80076B78(292);
        if (p) p = fn_80087698(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 292;
        fn_80025B18(&ViD_go_Modifiers, 15, &d);
    }
    { // 16: fn_800BA918
        ViD_GoDesc d;
        void* p;
        d.key = 16;
        d.p04 = (void*)"ViD_ENGTYPE_LOOkat";
        d.p08 = (void*)"LOO";
        d.p0C = (void*)"LookAt";
        d.p10 = (void*)".loo";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(116);
        if (p) p = fn_800BA918(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 116;
        fn_80025B18(&ViD_go_Modifiers, 16, &d);
    }
    { // 17: fn_80120F20
        ViD_GoDesc d;
        void* p;
        d.key = 17;
        d.p04 = (void*)"ViD_ENGTYPE_DUMMY";
        d.p08 = (void*)"MDF";
        d.p0C = (void*)"---";
        d.p10 = (void*)"---";
        d.p14 = (void*)"---";
        p = fn_80076B78(32);
        if (p) p = fn_80120F20(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 2048; d.size = 32;
        fn_80025B18(&ViD_go_Modifiers, 17, &d);
    }
    { // 18: __ct__3EFFFv
        ViD_GoDesc d;
        void* p;
        d.key = 18;
        d.p04 = (void*)"ViD_ENGTYPE_EFFects";
        d.p08 = (void*)"EFF";
        d.p0C = (void*)"Gfx Misc";
        d.p10 = (void*)".gfx";
        d.p14 = (void*)"Gfx";
        p = fn_80076B78(568);
        if (p) p = __ct__3EFFFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 568;
        fn_80025B18(&ViD_go_Modifiers, 18, &d);
    }
    { // 19: __ct__3ZDEFv
        ViD_GoDesc d;
        void* p;
        d.key = 19;
        d.p04 = (void*)"ViD_ENGTYPE_ZDE";
        d.p08 = (void*)"ZDE";
        d.p0C = (void*)"Event Zone";
        d.p10 = (void*)".zde";
        d.p14 = (void*)"Data";
        p = fn_80076B78(88);
        if (p) p = __ct__3ZDEFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 88;
        fn_80025B18(&ViD_go_Modifiers, 19, &d);
    }
    { // 20: __ct__3COBFv
        ViD_GoDesc d;
        void* p;
        d.key = 20;
        d.p04 = (void*)"ViD_ENGTYPE_COB";
        d.p08 = (void*)"COB";
        d.p0C = (void*)"Colmap";
        d.p10 = (void*)".coi";
        d.p14 = (void*)"Data";
        p = fn_80076B78(152);
        if (p) p = __ct__3COBFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 152;
        fn_80025B18(&ViD_go_Modifiers, 20, &d);
    }
    { // 21: fn_800A5D88
        ViD_GoDesc d;
        void* p;
        d.key = 21;
        d.p04 = (void*)"ViD_ENGTYPE_DYNamic";
        d.p08 = (void*)"DYN";
        d.p0C = (void*)"Dynamic";
        d.p10 = (void*)".dyn";
        d.p14 = (void*)"Physic";
        p = fn_80076B78(808);
        if (p) p = fn_800A5D88(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 4105; d.size = 808;
        fn_80025B18(&ViD_go_Modifiers, 21, &d);
    }
    { // 22: __ct__3SNKFv
        ViD_GoDesc d;
        void* p;
        d.key = 22;
        d.p04 = (void*)"ViD_ENGTYPE_SoundBank";
        d.p08 = (void*)"SNK";
        d.p0C = (void*)"Sound";
        d.p10 = (void*)".skm";
        d.p14 = (void*)"Sound";
        p = fn_80076B78(48);
        if (p) p = __ct__3SNKFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 48;
        fn_80025B18(&ViD_go_Modifiers, 22, &d);
    }
    { // 23: __ct__3SNFFv
        ViD_GoDesc d;
        void* p;
        d.key = 23;
        d.p04 = (void*)"ViD_ENGTYPE_SoundFx";
        d.p08 = (void*)"SNF";
        d.p0C = (void*)"Sound Area";
        d.p10 = (void*)".snf";
        d.p14 = (void*)"Sound";
        p = fn_80076B78(476);
        if (p) p = __ct__3SNFFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 8; d.size = 476;
        fn_80025B18(&ViD_go_Modifiers, 23, &d);
    }
    { // 24: __ct__2VPFv
        ViD_GoDesc d;
        void* p;
        d.key = 24;
        d.p04 = (void*)"ViD_ENGTYPE_ViewPoint";
        d.p08 = (void*)"VP";
        d.p0C = (void*)"ViewPoint";
        d.p10 = (void*)".vp";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(344);
        if (p) p = __ct__2VPFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 344;
        fn_80025B18(&ViD_go_Modifiers, 24, &d);
    }
    { // 25: __ct__3NOXFv
        ViD_GoDesc d;
        void* p;
        d.key = 25;
        d.p04 = (void*)"ViD_ENGTYPE_NOX";
        d.p08 = (void*)"NOX";
        d.p0C = (void*)"Novodex";
        d.p10 = (void*)".nox";
        d.p14 = (void*)"Physic";
        p = fn_80076B78(40);
        if (p) p = __ct__3NOXFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 8201; d.size = 40;
        fn_80025B18(&ViD_go_Modifiers, 25, &d);
    }
    { // 26: __ct__3CONFv
        ViD_GoDesc d;
        void* p;
        d.key = 26;
        d.p04 = (void*)"ViD_ENGTYPE_Constraint";
        d.p08 = (void*)"CON";
        d.p0C = (void*)"Constraint";
        d.p10 = (void*)".con";
        d.p14 = (void*)"Physic";
        p = fn_80076B78(40);
        if (p) p = __ct__3CONFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 40;
        fn_80025B18(&ViD_go_Modifiers, 26, &d);
    }
    { // 27: __ct__3LIPFv
        ViD_GoDesc d;
        void* p;
        d.key = 27;
        d.p04 = (void*)"ViD_ENGTYPE_LIPs";
        d.p08 = (void*)"LIP";
        d.p0C = (void*)"Lips";
        d.p10 = (void*)".lip";
        d.p14 = (void*)"Animation";
        p = fn_80076B78(124);
        if (p) p = __ct__3LIPFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 124;
        fn_80025B18(&ViD_go_Modifiers, 27, &d);
    }
    { // 28: fn_800B0494
        ViD_GoDesc d;
        void* p;
        d.key = 28;
        d.p04 = (void*)"ViD_ENGTYPE_GlobalGizmo";
        d.p08 = (void*)"GG";
        d.p0C = (void*)"Global Gizmo";
        d.p10 = (void*)".gg";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(36);
        if (p) p = fn_800B0494(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 36;
        fn_80025B18(&ViD_go_Modifiers, 28, &d);
    }
    { // 29: __ct__3AFXFv
        ViD_GoDesc d;
        void* p;
        d.key = 29;
        d.p04 = (void*)"ViD_ENGTYPE_AfterFX";
        d.p08 = (void*)"AFX";
        d.p0C = (void*)"After Graphic FX";
        d.p10 = (void*)".afx";
        d.p14 = (void*)"Gfx";
        p = fn_80076B78(40);
        if (p) p = __ct__3AFXFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 2; d.size = 40;
        fn_80025B18(&ViD_go_Modifiers, 29, &d);
    }
    { // 30: __ct__2LGFv
        ViD_GoDesc d;
        void* p;
        d.key = 31;
        d.p04 = (void*)"ViD_ENGTYPE_LocalGizmo";
        d.p08 = (void*)"LG";
        d.p0C = (void*)"Local Gizmo";
        d.p10 = (void*)".lg";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(44);
        if (p) p = __ct__2LGFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 44;
        fn_80025B18(&ViD_go_Modifiers, 31, &d);
    }
    { // 31: __ct__3VEGFv
        ViD_GoDesc d;
        void* p;
        d.key = 33;
        d.p04 = (void*)"ViD_ENGTYPE_VEGetation";
        d.p08 = (void*)"VEG";
        d.p0C = (void*)"Vegetation";
        d.p10 = (void*)".veg";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(752);
        if (p) p = __ct__3VEGFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 752;
        fn_80025B18(&ViD_go_Modifiers, 33, &d);
    }
    { // 32: __ct__3OCCFv
        ViD_GoDesc d;
        void* p;
        d.key = 35;
        d.p04 = (void*)"ViD_ENGTYPE_OCCluder";
        d.p08 = (void*)"OCC";
        d.p0C = (void*)"Occluder";
        d.p10 = (void*)".occ";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(52);
        if (p) p = __ct__3OCCFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 52;
        fn_80025B18(&ViD_go_Modifiers, 35, &d);
    }
    { // 33: __ct__2GZFv
        ViD_GoDesc d;
        void* p;
        d.key = 36;
        d.p04 = (void*)"ViD_ENGTYPE_GZone";
        d.p08 = (void*)"GZ";
        d.p0C = (void*)"Global Zone";
        d.p10 = (void*)".gzn";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(152);
        if (p) p = __ct__2GZFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 152;
        fn_80025B18(&ViD_go_Modifiers, 36, &d);
    }
    { // 34: __ct__2SPFv
        ViD_GoDesc d;
        void* p;
        d.key = 37;
        d.p04 = (void*)"ViD_ENGTYPE_SavePos";
        d.p08 = (void*)"SP";
        d.p0C = (void*)"Save Pos";
        d.p10 = (void*)".sp";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(52);
        if (p) p = __ct__2SPFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 52;
        fn_80025B18(&ViD_go_Modifiers, 37, &d);
    }
    { // 35: __ct__3TRGFv
        ViD_GoDesc d;
        void* p;
        d.key = 39;
        d.p04 = (void*)"ViD_ENGTYPE_TRailGenerator";
        d.p08 = (void*)"TRG";
        d.p0C = (void*)"Trail Generator";
        d.p10 = (void*)".trg";
        d.p14 = (void*)"Gfx";
        p = fn_80076B78(584);
        if (p) p = __ct__3TRGFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 584;
        fn_80025B18(&ViD_go_Modifiers, 39, &d);
    }
    { // 36: fn_80138FF8
        ViD_GoDesc d;
        void* p;
        d.key = 40;
        d.p04 = (void*)"ViD_ENGTYPE_RenDerParams";
        d.p08 = (void*)"RDP";
        d.p0C = (void*)"Render Parameters";
        d.p10 = (void*)".rdp";
        d.p14 = (void*)"Gfx";
        p = fn_80076B78(40);
        if (p) p = fn_80138FF8(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 2; d.size = 40;
        fn_80025B18(&ViD_go_Modifiers, 40, &d);
    }
    { // 37: fn_8015EE78
        ViD_GoDesc d;
        void* p;
        d.key = 41;
        d.p04 = (void*)"ViD_ENGTYPE_SoundLinker";
        d.p08 = (void*)"SNL";
        d.p0C = (void*)"Sound Linker";
        d.p10 = (void*)".snl";
        d.p14 = (void*)"Sound";
        p = fn_80076B78(164);
        if (p) p = fn_8015EE78(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 8; d.size = 164;
        fn_80025B18(&ViD_go_Modifiers, 41, &d);
    }
    { // 38: __ct__3VIFFv
        ViD_GoDesc d;
        void* p;
        d.key = 42;
        d.p04 = (void*)"ViD_ENGTYPE_VIsualFarm";
        d.p08 = (void*)"VIF";
        d.p0C = (void*)"Visual Farm";
        d.p10 = (void*)".vif";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(44);
        if (p) p = __ct__3VIFFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 44;
        fn_80025B18(&ViD_go_Modifiers, 42, &d);
    }
    { // 39: fn_8016EDA8
        ViD_GoDesc d;
        void* p;
        d.key = 44;
        d.p04 = (void*)"ViD_ENGTYPE_GRId";
        d.p08 = (void*)"GRI";
        d.p0C = (void*)"Grid";
        d.p10 = (void*)".gri";
        d.p14 = (void*)"Data";
        p = fn_80076B78(104);
        if (p) p = fn_8016EDA8(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 8200; d.size = 104;
        fn_80025B18(&ViD_go_Modifiers, 44, &d);
    }
    { // 40: fn_80172654
        ViD_GoDesc d;
        void* p;
        d.key = 45;
        d.p04 = (void*)"ViD_ENGTYPE_REPlication";
        d.p08 = (void*)"REP";
        d.p0C = (void*)"Online replication";
        d.p10 = (void*)".rep";
        d.p14 = (void*)"Data";
        p = fn_80076B78(96);
        if (p) p = fn_80172654(p);
        d.obj = p;
        d.f1C = 255; d.f24 = 1; d.kind = 9; d.size = 96;
        fn_80025B18(&ViD_go_Modifiers, 45, &d);
    }
    { // 41: fn_801755C8
        ViD_GoDesc d;
        void* p;
        d.key = 46;
        d.p04 = (void*)"ViD_ENGTYPE_BgVideO";
        d.p08 = (void*)"BVO";
        d.p0C = (void*)"Background Video";
        d.p10 = (void*)".bvo";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(128);
        if (p) p = fn_801755C8(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 2; d.size = 128;
        fn_80025B18(&ViD_go_Modifiers, 46, &d);
    }
    { // 42: fn_8017C20C
        ViD_GoDesc d;
        void* p;
        d.key = 48;
        d.p04 = (void*)"ViD_ENGTYPE_MaGMa";
        d.p08 = (void*)"MGM";
        d.p0C = (void*)"Magma";
        d.p10 = (void*)".mgm";
        d.p14 = (void*)"Data";
        p = fn_80076B78(76);
        if (p) p = fn_8017C20C(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 2; d.size = 76;
        fn_80025B18(&ViD_go_Modifiers, 48, &d);
    }
    { // 43: fn_801801E4
        ViD_GoDesc d;
        void* p;
        d.key = 49;
        d.p04 = (void*)"ViD_ENGTYPE_SharpShadow";
        d.p08 = (void*)"SHS";
        d.p0C = (void*)"Sharp Shadows";
        d.p10 = (void*)".shs";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(72);
        if (p) p = fn_801801E4(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 8; d.size = 72;
        fn_80025B18(&ViD_go_Modifiers, 49, &d);
    }
    { // 44: __ct__3GBVFv
        ViD_GoDesc d;
        void* p;
        d.key = 53;
        d.p04 = (void*)"ViD_ENGTYPE_GraphicBV";
        d.p08 = (void*)"GBV";
        d.p0C = (void*)"Graphic BV";
        d.p10 = (void*)".gbv";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(220);
        if (p) p = __ct__3GBVFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 220;
        fn_80025B18(&ViD_go_Modifiers, 53, &d);
    }
    { // 45: __ct__3SDPFv
        ViD_GoDesc d;
        void* p;
        d.key = 57;
        d.p04 = (void*)"ViD_ENGTYPE_SoundPrefetch";
        d.p08 = (void*)"SDP";
        d.p0C = (void*)"Sound Prefetch";
        d.p10 = (void*)".sdp";
        d.p14 = (void*)"Sound";
        p = fn_80076B78(60);
        if (p) p = __ct__3SDPFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 60;
        fn_80025B18(&ViD_go_Modifiers, 57, &d);
    }
    { // 46: fn_801AB2A0
        ViD_GoDesc d;
        void* p;
        d.key = 61;
        d.p04 = (void*)"ViD_ENGTYPE_CAMera";
        d.p08 = (void*)"CAM";
        d.p0C = (void*)"Camera";
        d.p10 = (void*)".cam";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(184);
        if (p) p = fn_801AB2A0(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 184;
        fn_80025B18(&ViD_go_Modifiers, 61, &d);
    }
    { // 47: fn_801ABD50
        ViD_GoDesc d;
        void* p;
        d.key = 62;
        d.p04 = (void*)"ViD_ENGTYPE_ROPe";
        d.p08 = (void*)"ROPe";
        d.p0C = (void*)"RxN-Rope";
        d.p10 = (void*)".rop";
        d.p14 = (void*)"Physic";
        p = fn_80076B78(1668);
        if (p) p = fn_801ABD50(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 1668;
        fn_80025B18(&ViD_go_Modifiers, 62, &d);
    }
    { // 48: __ct__3LRPFv
        ViD_GoDesc d;
        void* p;
        d.key = 65;
        d.p04 = (void*)"ViD_ENGTYPE_LocalRenderParams";
        d.p08 = (void*)"LRP";
        d.p0C = (void*)"Local Render Parameters";
        d.p10 = (void*)".lrp";
        d.p14 = (void*)"Gfx";
        p = fn_80076B78(64);
        if (p) p = __ct__3LRPFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 64;
        fn_80025B18(&ViD_go_Modifiers, 65, &d);
    }
    { // 49: __ct__3PNPFv
        ViD_GoDesc d;
        void* p;
        d.key = 66;
        d.p04 = (void*)"ViD_ENGTYPE_PfbiNstanceParams";
        d.p08 = (void*)"PNP";
        d.p0C = (void*)"Prefab Instance Parameters";
        d.p10 = (void*)".pnp";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(72);
        if (p) p = __ct__3PNPFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 72;
        fn_80025B18(&ViD_go_Modifiers, 66, &d);
    }
    { // 50: __ct__3WRGFv
        ViD_GoDesc d;
        void* p;
        d.key = 67;
        d.p04 = (void*)"ViD_ENGTYPE_WiResGen";
        d.p08 = (void*)"WRG";
        d.p0C = (void*)"Wires Generator";
        d.p10 = (void*)".wrg";
        d.p14 = (void*)"Graphic";
        p = fn_80076B78(92);
        if (p) p = __ct__3WRGFv(p);
        d.obj = p;
        d.f1C = 255; d.f24 = -1; d.kind = 9; d.size = 92;
        fn_80025B18(&ViD_go_Modifiers, 67, &d);
    }
    for (unsigned long i = 0; i < ViD_go_Modifiers.count; i++) {
        ViD_Mod* m = *(ViD_Mod**)((char*)ViD_go_Modifiers.data + i * ViD_go_Modifiers.stride + 0x1C);
        m->d13();
    }
}
#pragma pop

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
extern "C" void fn_80076C38(void* unused, ViD_ListRef* list, void* ref) {
    void* sp8 = ref;
    unsigned long n, i, key;
    n = list->count;
    key = *(unsigned long*)((char*)fn_80076CDC(*(unsigned short*)((char*)ref + 0xA)) + 0x1C);
    i = 0;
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
