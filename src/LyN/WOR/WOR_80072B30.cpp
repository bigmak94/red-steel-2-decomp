// ViD engine world-list loading (LyN): render-VP-able list, kd-tree insert, world flush/register,
// list end, action state machine, dyn-pool block free, memory defragmentation.
// Packet D0445, main.dol 80072B30-8007441C.
#include "LyN/lyn.h"

struct TOOkdNode;
struct BV_BoundingVolume;
struct ViD;

// list header (16 bytes): data, element stride, capacity, count
struct ViD_List { char* data; unsigned long stride; unsigned long max; unsigned long count; };

// pointer array header returned by a world element's virtual +0xC0: count at +2, array at +4
struct ViD_ModArr { char p0[2]; unsigned short n; void** arr; };

struct WOR {
    char pad00[0x40];
    char* p40;
    void Destroy(unsigned long a, unsigned long b);
    void Detach();
    void AfterLoading();
    void AfterLoadingPass2();
    void ComputingPass();
};

// virtual slot i of an object is at vptr + 8 + 4*i (two header words before the first virtual)
struct WOL_Base {
    virtual void v0(long);          // +0x08 deleting destructor (called with 1)
    virtual void* v1();             // +0x0C
    virtual void v2();              // +0x10
    virtual void* v3();             // +0x14 (iterator step)
    virtual void v4();              // +0x18
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34();
    virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44();
    virtual void d45();
    virtual void* v46(long);        // +0xC0
};

// K3D render root (lbl_8054E178)
struct K3D_S {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7();
    virtual void v8(long);          // +0x28
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13();
    virtual void d14(); virtual void d15();
    virtual void v16();             // +0x48
};

// SLib (lbl_8054E004)
struct SLib {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7();
    virtual void v8(long, long);    // +0x28
    void AfterLoading();
};

// engine object (OBJ): only the fields used here
struct OBJ {
    char p00[0x08];
    unsigned long f08;
    char p0C[0x14 - 0x0C];
    unsigned long f14;
    unsigned long f18;
    char p1C[0x2C - 0x1C];
    ViD_List list2C;                       // sub-object list (stride 0x30, count +0x38)
    char p3C[0x54 - 0x3C];
    void* p54;
    char p58[0x76 - 0x58];
    unsigned short s76;
    char p78[0x80 - 0x78];
    WOR* owner80;
    char p84[0x8C - 0x84];
    unsigned long f8C;
    char p90[0x94 - 0x90];
    void* p94;

    void CleanIfOld(unsigned long n);
    void ReallocateHierarchy();
    void ResetDynID();
};

// dynamic object (0x9c-byte pool element)
struct DYN {
    void DestroyReportList();
};

struct SnP_Manager {
    static SnP_Manager* po_GetManager();
    void CleanAllInactiveRef();
};

struct SCR2CPP {
    static void AfterLoading();
};

struct SCR {
    static void MemoryDefragmentation();
};

struct BIG {
    void DestroyAllTmpBuf();
};

// TOO dynamic pool: a block of 0x9c-byte elements with a sorted free list (head index at +0)
struct TOOdynblock { unsigned long head; unsigned long cap; unsigned long count; char* base; };
struct TOOdynpool { TOOdynblock** data; unsigned long count; unsigned long max; };

template <class T, class U, int N>
struct TOOvector {
    T* data;                               // +0
    U count;                               // +4
    U max;                                 // +6
    bool SetMaxSize(unsigned long n);
};

template <class T, class U, int N>
class TOOkdtree {
public:
    TOOkdNode* base;                       // +0 node array
    void AddToTree(TOOkdNode* node, T* obj, const U* mn, const U* mx);
    void ComputeChildPointers(const TOOkdNode* node, TOOkdNode** c1, TOOkdNode** c2);
};

class ViD {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual long v7(long);                 // +0x24
    virtual void v8(long);                 // +0x28
    unsigned long flags4;                  // +0x04
    char pad08[4];
    WOR* p0C;                              // +0x0C current world
    unsigned long n10;                     // +0x10 world count
    unsigned long n14;                     // +0x14 saved world count
    WOR* arr18[0x800];                     // +0x18 world list
    unsigned long f2018;
    unsigned long f201C;
    unsigned long f2020;
    char pad2024[0x2028 - 0x2024];
    WOL_Base* p2028;
    unsigned long n202C;
    WOL_Base* p2030;
    char pad2034[0x2038 - 0x2034];
    unsigned long f2038;
    unsigned long f203C;
    unsigned long n2040;
    char pad2044[0x2048 - 0x2044];
    unsigned long state2048;
    void (ViD::*cbA)();                    // +0x204C, 12-byte member function pointer
    char pad2058[0x2060 - 0x2058];
    unsigned long idArr2060[0x800];        // +0x2060, count at +0x4060
    unsigned long cnt4060;
    WOL_Base* p4064;
    unsigned long n4068;
    unsigned long f406C;
    unsigned long f4070;
    char pad4074[0x4094 - 0x4074];
    WOR** p4094;
    short* p4098;
    unsigned long n409C;
    WOR** p40A0;
    unsigned long n40A4;
    unsigned long f40A8;
    char* p40AC;
    unsigned long f40B0;
    char pad40B4[0x40BC - 0x40B4];
    ViD_List list40BC;                     // OBJ*
    char pad40CC[0x40E4 - 0x40CC];
    ViD_List list40E4;                     // OBJ*
    char pad40F4[4];
    ViD_List list40F8;                     // OBJ*
    char pad4108[4];
    unsigned long f410C;
    char pad4110[0x4124 - 0x4110];
    char pad4124[0x4174 - 0x4124];
    ViD_List list4174;                     // OBJ*
    char pad4184[4];
    ViD_List list4188;                     // DYN*
    char pad4198[0x41D0 - 0x4198];
    ViD_List listRenderVP;                 // OBJ*, +0x41D0

    void SetRenderVPAble(OBJ* o);
    void ResetRenderVPAble(OBJ* o, unsigned long idx);
    unsigned long u32_SearchRenderVPAbleObject(OBJ* o);
    void* b_LoadList_Preload(unsigned long id, WOL_Base** out);
    long b_LoadList_FlushWorlds(unsigned long a, unsigned long* b, unsigned long c, WOL_Base* d);
    long b_LoadList_RegisterWorlds(unsigned long a, unsigned long* b, unsigned long c, WOL_Base* d);
    void LoadList_CancelWorlds();
    long b_LoadList_Prepare(unsigned long a, unsigned long* b, unsigned long c);
    void LoadList_Duplicated(unsigned long a, bool b);
    void FlushAsyncDestroy();
    void FlushDynID();
    void LoadList_End(unsigned long a, unsigned long b);
    void LoadList_SwitchContext();
    void LoadList_ActionPrepare();
    void LoadList_ActionDestroy();
    void LoadList_ActionEnd();
    void LoadList_MemoryDefragmentation();
    void StopRayCastOptim();
    void StartRayCastOptim();
    void UpdateRenderSecto();
    void UpdateAllDisplayMatrix();
    void UpdateObjectsBVChange(BV_BoundingVolume* bv);
    void FillLists(unsigned long a, unsigned long b);
    void FillListsGroup();
    void CallCallback(unsigned long id, void* p);
    static void LoadTextures(WOR** arr, unsigned long n);
};

extern "C" void fn_80072A64(TOOvector<OBJ*, unsigned short, 0>* v, unsigned long n);
extern "C" void fn_80025044(void* list, long idx);
extern "C" void fn_80025120(void* list);
extern "C" void fn_80025170(void* list);
extern "C" void fn_80025230(void* list, void* elemPtr);
extern "C" void fn_80025420(void* list, unsigned long idx, void* elemPtr);
extern "C" void fn_80025548(void* list, unsigned long idx);
extern "C" void fn_80024D20(void* lock);
extern "C" void fn_80024D24(void* lock);
extern "C" void fn_800312A4(unsigned long id, void* out, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_801117E4(void* o, unsigned long a, unsigned long b);
extern "C" long fn_801ABC0C(void* list, unsigned long key, unsigned long* out);
extern "C" void fn_8022F37C(void* p);
extern "C" void fn_80031E0C(void* p);
extern "C" void* fn_80073898(void* self, short flag);
extern "C" void fn_8027E3AC(K3D_S* k3d, long flag);
extern "C" void fn_8006D154(ViD* self);
extern "C" void fn_8006D3F0(ViD* self);
extern "C" void fn_80074A34(WOR** arr, unsigned long n, long flag);
extern "C" void fn_80074AF0(WOR** arr, unsigned long n, long flag);
extern "C" void fn_80074F14(ViD* self, long flag);
extern "C" long fn_80165678();
extern "C" void fn_8039E710();
extern "C" void fn_8039E914();
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long type);
extern "C" void* fn_80007368(void* heap);
void IO_JOystickStopRumble();
extern "C" void SCR2CPP_InitializeModels();
void* LOA_pt_KeySearchAddress(unsigned long key, unsigned long x);
void LOA_Resolve(BIG* big, unsigned long x);
extern "C" void fn_80073E84(long on);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

extern ViD* lbl_8054DD84;                  // the ViD singleton
extern BIG* lbl_8054DD80;
extern K3D_S* lbl_8054E178;
extern SLib* lbl_8054E004;
extern long lbl_8054EAA8;
extern long lbl_8054E17C;
extern long lbl_8054D120;
extern TOOdynpool* lbl_8054DD94;
extern char lbl_804A807C[0x100];           // engine heap
extern char lbl_8052F9E8[0x18];            // lock

inline OBJ* ViD_AtOBJ(const ViD_List& l, unsigned long i) { return *(OBJ**)(l.data + i * l.stride); }

// ---------------------------------------------------------------------------------------------
// kd-tree insert of an object box (leaf: vector of OBJ*, inner: split plane per axis)
template <class T, class U, int N>
void TOOkdtree<T, U, N>::AddToTree(TOOkdNode* node, T* obj, const U* mn, const U* mx) {
    bool e2, e1;
    TOOvector<T*, unsigned short, 0>* leaf;
    unsigned long w = *(unsigned long*)node;
    unsigned long tag = w & 3;
    if (tag == 3) {
        leaf = (TOOvector<T*, unsigned short, 0>*)(w & ~3UL);
        bool ok;
        if (leaf->data == 0 || leaf->count == leaf->max) {
            unsigned long mx = leaf->max;
            unsigned long n = (unsigned short)((mx * 3) / 2 + 4);
            if ((long)n > (long)(mx * 2)) n = (unsigned short)(mx * 2);
            if (n < 4) n = 4;
            ok = leaf->SetMaxSize(n);
        } else {
            ok = true;
        }
        if (ok) {
            leaf->data[leaf->count] = obj;
            fn_80072A64((TOOvector<OBJ*, unsigned short, 0>*)leaf, leaf->count + 1);
        }
    } else {
        float split = *(float*)node;
        e1 = split > ((const float*)mn)[tag];
        e2 = split < ((const float*)mx)[tag];
        TOOkdNode* c1;
        TOOkdNode* c2;
        ComputeChildPointers(node, &c1, &c2);
        if (e1) AddToTree(c1, obj, mn, mx);
        if (e2) AddToTree(c2, obj, mn, mx);
    }
}

// ---------------------------------------------------------------------------------------------
void ViD::SetRenderVPAble(OBJ* o) {
    o->f14 |= 0x2000;
    if ((flags4 & 0x10000) == 0) fn_80025230(&listRenderVP, &o);
}

void ViD::ResetRenderVPAble(OBJ* o, unsigned long idx) {
    o->f14 &= ~0x2000UL;
    fn_80025548(&listRenderVP, idx);
}

unsigned long ViD::u32_SearchRenderVPAbleObject(OBJ* o) {
    for (unsigned long i = 0; i < listRenderVP.count; i++) {
        if (ViD_AtOBJ(listRenderVP, i) == o) return i;
    }
    return 0xFFFFFFFFUL;
}

extern "C" long fn_80072D20(void* self, unsigned long* a, float* b, unsigned long* c) {
    *a = 0;
    *b = 0.0f;
    *c = 0;
    return 0;
}

// ---------------------------------------------------------------------------------------------
void* ViD::b_LoadList_Preload(unsigned long id, WOL_Base** out) {
    WOL_Base* tmp = 0;
    fn_800312A4(id, &tmp, f2020, 0, 0);
    LOA_Resolve(lbl_8054DD80, 0);
    if (*out) (*out)->v2();
    WOL_Base* t = tmp;
    *out = t;
    return t->v1();
}

// unload pass: drop worlds of the current list that are not in the new one
// NONMATCHING: 99.5% register numbering of the loop temporaries (n202C flag / pooled ptmf base / element pointer) and the operand order of the three id compares
// pool_data on: the target reaches its three member-function-pointer constants (lbl_8044A470) through one base register
#pragma pool_data on
long ViD::b_LoadList_FlushWorlds(unsigned long a, unsigned long* b, unsigned long c, WOL_Base* d) {
    bool r30;
    unsigned long i;
    bool remove;
    unsigned long r25;
    r30 = (n202C != 0);
    r25 = 0;
    for (i = 0; i < n10; i++) {
        remove = true;
        if (arr18[i] != 0 && (a != 0 || cbA == &ViD::LoadList_ActionEnd)) {
            unsigned long local;
            long r18 = fn_801ABC0C((char*)this + 0x4074, *(unsigned long*)arr18[i], &local);
            WOL_Base* it = (WOL_Base*)d->v3();
            while (it->v3() != 0) {
                void* ret = it->v1();
                if (*(unsigned long*)ret == *(unsigned long*)arr18[i]) {
                    if (r18 == 0) {
                        remove = false;
                    } else if (b == 0) {
                        remove = (lbl_8054D120 == 0);
                    } else if (local < c && b[local] != 0) {
                        remove = false;
                    }
                    break;
                }
                it->v2();
            }
            if (it != 0) it->v0(1);
            if (remove && r30 && cbA == &ViD::LoadList_ActionPrepare) {
                remove = false;
                WOL_Base* it2 = (WOL_Base*)p4064->v3();
                while (it2->v3() != 0) {
                    void* ret2 = it2->v1();
                    if (*(unsigned long*)ret2 == *(unsigned long*)arr18[i]) {
                        remove = true;
                        break;
                    }
                    it2->v2();
                }
                if (it2 != 0) it2->v0(1);
            }
        }
        if (remove) {
            p40A0[r25++] = arr18[i];
            arr18[i] = arr18[n10 - 1];
            arr18[n10 - 1] = 0;
            n10--;
            i--;
        }
    }
    n40A4 = r25;

    // second pass: worlds of the other list that are not found go to the 4094 list
    if (a != 0 && p2030 != 0 && cbA != &ViD::LoadList_ActionEnd) {
        unsigned long i = 0;
        while (i < n10) {
            bool r18 = true;
            WOL_Base* it = (WOL_Base*)p2030->v3();
            while (it->v3() != 0) {
                void* ret = it->v1();
                if (*(unsigned long*)ret == *(unsigned long*)arr18[i]) {
                    r18 = false;
                    break;
                }
                it->v2();
            }
            if (it != 0) it->v0(1);
            if (r18) {
                p4094[n409C++] = arr18[i];
                arr18[i] = arr18[n10 - 1];
                arr18[n10 - 1] = 0;
                n10--;
                i--;
            }
            i++;
        }
    }

    fn_80025170(&list40F8);
    bool r29 = (a == 0);
    for (unsigned long i = 0; i < list40BC.count; i++) {
        OBJ* o = ViD_AtOBJ(list40BC, i);
        if (o != 0 && o->f8C == 0 && (o->f18 & 0x10000000)) {
            bool r8 = r29;
            if (!r8) {
                for (unsigned long k = 0; k < r25; k++) {
                    if (o->owner80 == p40A0[k]) {
                        r8 = true;
                        break;
                    }
                }
            }
            if (!r8) {
                for (unsigned long k = 0; k < n409C; k++) {
                    if (o->owner80 == p4094[k]) {
                        r8 = true;
                        break;
                    }
                }
            }
            if (r8) {
                if (!(o->f18 & 2)) {
                    fn_80025230(&list40F8, &o);
                } else {
                    o->owner80 = 0;
                }
            }
        }
    }
    LoadList_Duplicated(a, false);

    for (unsigned long k = 0; k < r25; k++) {
        if (lbl_8054DD84->p0C == p40A0[k]) {
            f40B0 = 1;
            memcpy(p40AC, lbl_8054DD84->p0C->p40, 0xE4);
            lbl_8054DD84->p0C = 0;
        }
        p40A0[k]->Destroy(a, 0);
    }
    for (unsigned long k = 0; k < n409C; k++) {
        p4094[k]->Detach();
    }
    if (a == 0) LoadList_Duplicated(a, true);
    if (n10 != 0 && lbl_8054DD84->p0C == 0) {
        lbl_8054DD84->p0C = arr18[n10 - 1];
    }
    unsigned long r18 = n409C;
    if (r18 != 0) {
        void* info = fn_80007368(lbl_804A807C);
        p4098 = (short*)fn_800400DC(lbl_804A807C, r18 * 2, *(unsigned long*)((char*)info + 0x24));
        for (unsigned long k = 0; k < n409C; k++) p4098[k] = (short)-1;
    }
    return 1;
}
#pragma pool_data reset

// NONMATCHING: 98.3% register numbering (the target keeps the id in r31 and the parameters in r27-r29; ours the id in r27); logic verified
long ViD::b_LoadList_RegisterWorlds(unsigned long a, unsigned long* b, unsigned long c, WOL_Base* d) {
    WOL_Base* it;
    unsigned long id;
    cnt4060 = 0;
    n14 = n10;
    it = (WOL_Base*)d->v3();
    while (it->v3() != 0) {
        void* ret1 = it->v1();
        if (*(unsigned long*)ret1 != 0) {
            unsigned long local;
            void* ret2 = it->v1();
            long r3 = fn_801ABC0C((char*)this + 0x4074, *(unsigned long*)ret2, &local);
            bool flag = true;
            if (r3 != 0) {
                if (b != 0) {
                    if (local < c && b[local] == 0) flag = false;
                } else if (lbl_8054D120 == 0) {
                    flag = false;
                }
            }
            if (flag) {
                id = *(unsigned long*)it->v1();
                void* res = LOA_pt_KeySearchAddress(id, 0);
                if (res != 0) {
                    id = 0;
                    for (unsigned long k = 0; k < n409C; k++) {
                        if ((unsigned long)p4094[k] == *(unsigned long*)res) {
                            short idx = (short)cnt4060;
                            p4098[k] = idx;
                            break;
                        }
                    }
                }
                unsigned long cnt = cnt4060;
                if (cnt < 0x800) {
                    idArr2060[cnt] = id;
                    cnt4060 = cnt + 1;
                }
            }
        }
        it->v2();
    }
    if (it != 0) it->v0(1);
    return 1;
}

void ViD::LoadList_CancelWorlds() {
    for (unsigned long i = n10; i < n14; i++) {
        WOR* w = arr18[i];
        if (w != 0) {
            w->Destroy(0, 0);
            arr18[i] = 0;
        }
    }
    LoadList_Duplicated(0, true);
    fn_80025120((char*)this + 0x4124);
}

long ViD::b_LoadList_Prepare(unsigned long a, unsigned long* b, unsigned long c) {
    WOL_Base* d = (n202C != 0) ? p2028 : p4064;
    StopRayCastOptim();
    long ret = 0;
    if (b_LoadList_FlushWorlds(a, b, c, d)) {
        if (b_LoadList_RegisterWorlds(a, b, c, d)) ret = 1;
    }
    return ret;
}

void ViD::LoadList_Duplicated(unsigned long a0, bool b) {
    unsigned long a = a0;
    unsigned long i;
    unsigned long busy = f203C;
    if (!b) {
        for (i = 0; i < list40F8.count; i++) {
            OBJ* o = ViD_AtOBJ(list40F8, i);
            if (!(o->f18 & 2)) fn_801117E4(o, a, 0);
        }
        fn_80025170(&list40F8);
        return;
    }
    for (i = 0; i < list40BC.count; i++) {
        OBJ* o = ViD_AtOBJ(list40BC, i);
        if (o != 0 && o->f8C == 0) {
            if (a) o->f18 |= 4;
            else o->f18 &= ~4UL;
        }
    }
    if (busy != 0) return;
    if (a != 0) {
        for (i = 0; i < list4188.count; i++) {
            void* o = *(void**)(list4188.data + i * list4188.stride);
            if (o != 0 && *(void**)((char*)o + 0x54) != 0) {
                if (LOA_pt_KeySearchAddress((unsigned long)*(void**)((char*)o + 0x54), 0) == 0) {
                    fn_80031E0C(o);
                    fn_80073898(o, 1);
                    fn_80025548(&list4188, i);
                    i--;
                }
            }
        }
    } else {
        FlushDynID();
    }
}

void ViD::FlushAsyncDestroy() {
    for (unsigned long i = 0; i < list4174.count; i++) {
        OBJ* o = ViD_AtOBJ(list4174, i);
        if (o != 0) {
            o->ResetDynID();
            fn_801117E4(o, 0, 0);
            o = 0;
            fn_80025420(&list4174, i, &o);
        }
    }
    fn_80025170(&lbl_8054DD84->list40E4);
}

void ViD::FlushDynID() {
    for (unsigned long i = 0; i < list4188.count; i++) {
        void* o = *(void**)(list4188.data + i * list4188.stride);
        if (o != 0) {
            fn_80031E0C(o);
            fn_80073898(o, 1);
        }
    }
    fn_80025170(&lbl_8054DD84->list4188);
}

void ViD::LoadList_End(unsigned long a, unsigned long b) {
    WOR* w;
    unsigned long i;
    unsigned long r8 = 0;
    for (i = n10; i < n14; i++) {
        w = arr18[i];
        if (w == 0) {
            r8++;
        } else if (r8 != 0) {
            arr18[i - r8] = w;
        }
    }
    n10 = n14 - r8;
    if (n10 == 0) return;
    if (lbl_8054DD84->p0C == 0 || f40B0 != 0) {
        lbl_8054DD84->p0C = arr18[n10 - 1];
        f40B0 = 0;
    }
    FlushAsyncDestroy();
    FillLists(a, b);
    if (a != 0) {
        IO_JOystickStopRumble();
        FillListsGroup();
        UpdateObjectsBVChange(0);
        UpdateAllDisplayMatrix();
        UpdateRenderSecto();
        StartRayCastOptim();
        if (b != 0) fn_8006D154(this);
        else fn_8006D3F0(this);
        lbl_8054DD84->CallCallback(7, 0);
        lbl_8054E178->v16();
    } else {
        SCR2CPP::AfterLoading();
        for (unsigned long i = 0; i < n10; i++) {
            if (arr18[i] != 0) arr18[i]->AfterLoading();
        }
        for (unsigned long i = 0; i < n10; i++) {
            if (arr18[i] != 0) arr18[i]->AfterLoadingPass2();
        }
        for (unsigned long i = 0; i < n10; i++) {
            if (arr18[i] != 0) arr18[i]->ComputingPass();
        }
        UpdateObjectsBVChange(0);
        UpdateAllDisplayMatrix();
        UpdateRenderSecto();
        if (fn_80165678() != 0) SCR2CPP_InitializeModels();
        FillListsGroup();
        StartRayCastOptim();
        LoadTextures(arr18, n10);
        fn_80074A34(arr18, n10, 1);
        fn_80074AF0(arr18, n10, 1);
        fn_8039E710();
        fn_8039E914();
        lbl_8054E004->AfterLoading();
        fn_8006D3F0(this);
        fn_80073E84(0);
    }
    lbl_8054DD80->DestroyAllTmpBuf();
}

void ViD::LoadList_SwitchContext() {
    if (state2048 == 1) state2048 = 2;
    else state2048 = 1;
}

void ViD::LoadList_ActionPrepare() {
    f410C = 0x40E5;
    b_LoadList_Prepare(1, (unsigned long*)f4070, f406C);
    f410C = 0x40D1;
    fn_8027E3AC(lbl_8054E178, 1);
    UpdateRenderSecto();
    StartRayCastOptim();
    cbA = &ViD::LoadList_ActionDestroy;
}

void ViD::LoadList_ActionDestroy() {
    unsigned long i, r29;
    bool r28;
    v7(1);
    r28 = false;
    i = 0;
    r29 = 0;
    for (; i < list40E4.count; i++) {
        if (v7(0) != 0) {
            r28 = true;
            break;
        }
        OBJ* o = ViD_AtOBJ(list40E4, i);
        if (o != 0) {
            if (o->s76 == 0) {
                if (o->f18 & 0x10000000) o->ResetDynID();
                fn_801117E4(o, 1, 1);
                o = 0;
                fn_80025420(&list40E4, i, &o);
                r29++;
                if (r29 == n2040) break;
            } else {
                o->s76--;
                r28 = true;
            }
        }
    }
    if (!r28 && r29 != n2040) {
        fn_80025170(&lbl_8054DD84->list40E4);
        LoadList_Duplicated(1, true);
        lbl_8054E17C = 1;
        lbl_8054E178->v8(0);
        LoadList_SwitchContext();
    }
}

// NONMATCHING: 95.9% scheduling of the f203C / f2018 / lbl_8054E17C / r29 / r30 block before fn_8027E3AC; __ptmf_null is lbl_8042DF28 in the target (label name); logic verified
void ViD::LoadList_ActionEnd() {
    if (f203C == 0 && f2038 == 0) return;
    if (f40A8 != 0) lbl_8054E004->v8(5, 0);
    f2038 = 0;
    bool r30 = (n202C != 0);
    if (f203C != 0) LoadList_CancelWorlds();
    if (r30) {
        if (f203C == 0) {
            b_LoadList_FlushWorlds(0, (unsigned long*)f4070, f406C, p2028);
            if (p4064 != 0) p4064->v2();
            p4064 = p2028;
            p2028 = 0;
            n4068 = n202C;
        }
        if (p2028 != 0) {
            p2028->v2();
            p2028 = 0;
        }
        n202C = 0;
    }
    f2018 = 0;
    r30 = !r30;
    bool r29 = (f203C == 0);
    lbl_8054E17C = 0;
    fn_8027E3AC(lbl_8054E178, 0);
    if (f203C == 0) {
        StopRayCastOptim();
        LoadList_End(r29, r30);
    }
    if (p2030 != 0) {
        p2030->v2();
        p2030 = 0;
    }
    fn_80074F14(this, 1);
    cbA = 0;
    state2048 = 2;
}

void ViD::LoadList_MemoryDefragmentation() {
    SnP_Manager::po_GetManager()->CleanAllInactiveRef();
    if (n202C != 0) {
        for (unsigned long r26 = 0; r26 < list40BC.count; r26++) {
            OBJ* o = ViD_AtOBJ(list40BC, r26);
            o->CleanIfOld(1);
            if (o->f08 != 0) o->ReallocateHierarchy();
            unsigned long n2C = o->list2C.count, r24;
            for (r24 = 0; r24 < n2C; r24++) {
                WOL_Base* elt = *(WOL_Base**)(o->list2C.data + r24 * o->list2C.stride);
                long typ = *(unsigned short*)((char*)elt + 0xA);
                switch (typ) {
                case 0x15:
                    ((DYN*)elt)->DestroyReportList();
                    break;
                case 0xA:
                    elt->v4();
                    break;
                case 3: {
                    ViD_ModArr* r28 = (ViD_ModArr*)elt->v46(0);
                    if (r28 != 0) {
                        for (long r23 = 0; r23 < r28->n; r23++) {
                            char* r22 = (char*)r28->arr[r23];
                            if (r22 != 0) {
                                if (*(void**)(r22 + 0x10) != 0) {
                                    fn_8022F37C(*(void**)(r22 + 0x10));
                                    *(void**)(r22 + 0x10) = 0;
                                }
                            }
                        }
                    }
                    break;
                }
                }
            }
        }
    }
    SCR::MemoryDefragmentation();
    LoadList_SwitchContext();
}

#pragma dont_inline on
// fn_80073898 (DYN pool): unlink a dyn element from its pool block; frees the block when empty
// NONMATCHING: 99.1% scratch register numbering in the free-list insert (block pointer r6 vs target r5, its base r5 vs r8); string label name; logic verified
extern "C" void* fn_80073898(void* self, short flag) {
    if (self != 0) {
        fn_80025044((char*)self + 0x2C, -1);
        if (flag > 0) {
            unsigned long i;
            TOOdynpool* pool = lbl_8054DD94;
            for (i = 0; i < pool->count; i++) {
                TOOdynblock* e = pool->data[i];
                unsigned long k = (unsigned long)((char*)self - e->base) / 0x9C;
                bool freed;
                if (k < e->cap) {
                    unsigned long head = e->head;
                    if (head == 0xFFFFFFFFUL || k < head) {
                        *(unsigned long*)(e->base + k * 0x9C) = head;
                        e->head = k;
                    } else {
                        unsigned long prev = head;
                        unsigned long cur = *(unsigned long*)(e->base + head * 0x9C);
                        while (cur != 0xFFFFFFFFUL && cur < k) {
                            prev = cur;
                            cur = *(unsigned long*)(e->base + cur * 0x9C);
                        }
                        *(unsigned long*)(e->base + prev * 0x9C) = k;
                        *(unsigned long*)(e->base + k * 0x9C) = cur;
                    }
                    e->count--;
                    freed = true;
                } else {
                    freed = false;
                }
                if (!freed) continue;
                if (e->count != 0) goto done;
                unsigned long r27, nc, r26, r25;
                TOOdynblock* e2 = pool->data[i];
                if (e2 != 0 && e2->count != 0) {
                    r25 = e2->head;
                    r26 = 0;
                    r27 = 0;
                    for (; r26 < e2->cap; r26++, r27 += 0x9C) {
                        if (r25 == 0xFFFFFFFFUL || r26 < r25) {
                            fn_80073898(e2->base + r27, -1);
                        } else {
                            r25 = *(unsigned long*)(e2->base + r25 * 0x9C);
                        }
                    }
                    e2->head = 0;
                    e2->count = 0;
                }
                fn_800403C4(lbl_804A807C, pool->data[i]);
                if (i != pool->count - 1) memcpy(&pool->data[i], &pool->data[pool->count - 1], 4);
                nc = pool->count - 1;
                if (nc > pool->max) {
                    if (nc != pool->max) {
                        if (pool->count > nc) pool->count = nc;
                        void* p = fn_80040610(lbl_804A807C, pool->data, nc * 4, 0x10);
                        if (!(nc != 0 && p == 0)) {
                            pool->data = (TOOdynblock**)p;
                            pool->max = nc;
                        }
                    }
                }
                pool->count = nc;
                goto done;
            }
            fn_800068C0("[TOOdynpool]ERR1002: Pointer not in pools.\n");
        }
    }
done:
    return self;
}
#pragma dont_inline reset

extern "C" void fn_80073E84(long on) {
    fn_80024D20(lbl_8052F9E8);
    if (on) {
        lbl_8054EAA8 = lbl_8054EAA8 + 1;
    } else if (*(volatile long*)&lbl_8054EAA8 != 0) {
        lbl_8054EAA8 = lbl_8054EAA8 - 1;
    }
    fn_80024D24(lbl_8052F9E8);
}

extern "C" long fn_8007441C() {
    return 0;
}

// file-local caller: forces the kd-tree template member to be instantiated in this unit
static void ViD_TreeInsertBox(TOOkdtree<OBJ, MTH_tt_Vector3, 0>* t, TOOkdNode* node, OBJ* o,
                              const MTH_tt_Vector3* mn, const MTH_tt_Vector3* mx) {
    t->AddToTree(node, o, mn, mx);
}
