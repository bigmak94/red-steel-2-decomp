// Engine WOR (world) and OBJ-list functions of packet D0546: main.dol 0x8011C400-0x8011E048 (WOR ctor/dtor, Destroy,
// Reinit/Detach/Apply, world loader fn_8011C870, pass walkers, OBJ list helpers, script-native registration fn_8011D398,
// TYPE_Fog, fn_8011E010).
// Layout (WOR): list04 = TOOarray at +4 (OBJ* elements, stride 4), list18 = TOOarray at +0x18 (modifier apply list),
// list2c = TOOarray at +0x2c, p40 = heap block (0xE4 bytes), p44..p58 = flags/pointers (see ctor).
// OBJ vtable: a virtual slot k is at vptr + 8 + 4k (two header words before the first virtual, no RTTI).

#include "LyN/lyn.h"

struct WOR;
struct OBJ;
struct ViD;

struct TOOarray { void* data; unsigned long stride; unsigned long max; unsigned long count; };

extern char lbl_804A807C[0x480];                 // engine heap (fn_800400DC / fn_800403C4)
extern ViD* lbl_8054DD84;                        // ViD universe
extern void* lbl_8054DD80;                       // loader
extern char ViD_go_Modifiers[0x1C];              // modifier table
extern char lbl_804B2904[0x28];                  // callback table (script natives)
extern void** lbl_8054DE1C;                      // pointer stack base
extern unsigned long lbl_8054DE20;               // pointer stack byte cursor
extern unsigned long lbl_8054DE24;               // pointer stack count

extern "C" void fn_80025028(void* list);
extern "C" void fn_80025044(void* list, long flag);
extern "C" void fn_80025120(void* list);
extern "C" int fn_80025094(void* list, unsigned long stride, unsigned long max, long flag);
extern "C" void fn_80025230(void* list, const void* elem);
extern "C" void fn_80025548(void* list, unsigned long idx);
extern "C" void* fn_80025A9C(void* map, unsigned long key, unsigned long zero);
extern "C" void fn_80025B18(void* table, unsigned long key, void* entry);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80285840(void* p);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" long fn_80031E0C(void* p);
extern "C" unsigned long fn_80137728(ViD* u, void* p, unsigned long cur, unsigned long* ver);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" void fn_8002DD9C(void* dst, void* cur, unsigned char n, const char* tag);
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, void* a, long b);
extern "C" void fn_80083024(const char* fmt, unsigned long id, ...);
extern "C" void fn_80113E74();
extern "C" void* __ct__3WORFv(void* p);
extern "C" void fn_802A26F0(void* buf);
extern "C" void fn_802A2720(void* buf, long flag);
extern "C" const MTH_tt_Matrix44* fn_802A2B1C(void* buf);
extern "C" float fn_802A2B3C(void* buf);
extern "C" void fn_802A2B44(void* cam, float f);
void BAS_SetLastError(...);
struct K3D_BasicCamera { void SetMatrix(const MTH_tt_Matrix44* m); };
extern "C" K3D_BasicCamera* fn_800829C0(void* universe, long id);
struct ViD_tt_View;

unsigned long LOA_u32_GetRefCount(void* p);
extern "C" void fn_801117E4(void* o, unsigned long a, unsigned long b);
extern "C" void fn_80079810(void* universe, void* p);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_8007E434(long v);
extern "C" void fn_8002CE84(void* dst, void* stream, long a, long b);
extern "C" long fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);
void SCR_eval_KEYWORD_field(unsigned long* p);
extern "C" void fn_8011E070();
extern "C" void fn_8011E718();
extern "C" void fn_8011E72C();
extern "C" void fn_8011ED6C();
extern "C" void fn_8011E820();
extern "C" void fn_8011E868();
extern "C" void fn_8011E8AC();
extern "C" void fn_8011E8F4();
extern "C" void fn_8011E974();
extern "C" void fn_8011E9BC();
extern "C" void fn_8011EA00();
extern "C" void fn_8011EA6C();
extern "C" void fn_8011ECA4();
extern "C" void fn_8011ED14();
extern "C" void fn_8011E2A4();
extern "C" char* fn_8011E010(char* pc);
extern "C" void fn_8011E138();
extern "C" void fn_8011EE84();
extern "C" void fn_8011EFC4();
extern "C" void fn_8011E7EC();
extern "C" void fn_8011F17C();
extern "C" void fn_8011EEBC();
extern "C" void fn_8011EFFC();
extern "C" void fn_8011E2DC();
extern "C" void fn_8011E680();
extern "C" void fn_8011F144();
extern "C" void fn_8011F10C();
extern "C" void fn_8011E0D4();
extern "C" void fn_8011E340();
extern "C" void fn_8011E6CC();
extern "C" void fn_8011E234();
extern "C" void fn_8011E3A4();
extern "C" void fn_8011E440();
extern "C" void fn_8011F214();
extern "C" void fn_8011F274();
extern "C" void fn_8011F318();
extern "C" void fn_8011E4B4();
extern "C" void fn_8011E510();
extern "C" void fn_8011E550();
extern "C" void fn_8011E584();
extern "C" void fn_8011E5C4();
extern "C" void fn_8011E634();
extern "C" void fn_8011EB8C();
extern "C" void fn_8011EBFC();
char* TYPE_Fog(unsigned long* p);

// engine object: vtable at +0 (see the header note), flags, owner and hierarchy fields used by the WOR code
struct OBJ {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void v3(unsigned long, unsigned long);   // slot 3
    virtual void v4();   // slot 4
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void v52();   // slot 52
    virtual void v53();   // slot 53
    virtual void v54();   // slot 54
    virtual void v55();   // slot 55
    unsigned long f4;                            // +0x04 flags
    struct OBJHie* hie8;                         // +0x08 hierarchy link (first word = OBJ*)
    char p0C[0x0c];
    union { WOR* owner18; unsigned long f18; };  // +0x18 owner world / flag word
    char p1C[0x40 - 0x1C];
    unsigned long f40;                           // +0x40 flags (bit 0 = clear slot in ViD table)
    char p44[0x60 - 0x44];
    unsigned long f60;                           // +0x60 object id (printed on error)
    char p64[0x8c - 0x64];
    unsigned long f8c;                           // +0x8C
    void SetTickApply();
    int b_SameTickApply();
    void RestoreMatrixFromInit();
    void Detach();
    void AfterLoading();
    void AfterLoadingPass2();
    void ComputingPass();
    void AfterReinitPass();
    void CleanGeometricData();
};

struct OBJHie { OBJ* owner; };

// modifier factory record (ViD_go_Modifiers entry, +0x18 = object): slot 51 creates a modifier from a 12-byte record
struct ViD_Factory {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual long create51(unsigned long zero, unsigned long id, void* elem);
};

struct ViD {
    char p00[0x10];
    unsigned long count10;                       // +0x10 number of worlds
    char p14[0x40B4 - 0x14];
    unsigned long f40B4;                         // +0x40B4 current world (cleared when destroyed)
    char p40B8[0x7140 - 0x40B8];
    unsigned long f7140;                         // +0x7140 world-loading state (inverted flag)
    void ModifierApply(TOOarray* list, WOR* w);
    void ModifierApplyAlways(TOOarray* list, WOR* w);
    unsigned char* pu8_ViewLoad(ViD_tt_View* view, unsigned char* cur);
    long b_LoadList_HasAsync();
};

// world: list04 (OBJ* elements, stride 4), list18 (modifier apply list), list2c; p40 heap block, p44..p58 state
struct WOR {
    unsigned long f00;                           // +0x00 (copied from the request by the loader)
    TOOarray list04;                             // +0x04
    char p14[4];
    TOOarray list18;                             // +0x18
    char p28[4];
    TOOarray list2c;                             // +0x2C
    char p3C[4];
    void* p40;                                   // +0x40 heap block (0xE4 bytes)
    unsigned long f44;                           // +0x44 AfterLoading done flag
    char* p48;                                   // +0x48 0x100 x 0x2C8 entry table
    char* p4C;                                   // +0x4C heap block
    unsigned long f50;                           // +0x50
    unsigned long f54;                           // +0x54
    unsigned long f58;                           // +0x58 flags
    WOR();
    ~WOR();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Destroy(unsigned long p1, unsigned long p2);
    void Reinit();
    void Detach();
    void Apply();
    void ApplyAlways();
    void AfterLoadingPass2();
    void ComputingPass();
    void AfterReinitPass();
    void ReinitObjMatrix();
    void AfterLoading();
    void AfterLoadingObjects();
    long i_OBJListSearch(OBJ* o);
    void SectoAfterLoading();
    void* LoadSectoFromBuffer(unsigned long* cur);       // defined with the loader of world files (WOR_8011F414)
};

// ---- WOR::WOR ----
WOR::WOR() {
    fn_80025028(&list04);
    fn_80025028(&list18);
    fn_80025028(&list2c);
    unsigned long* t = fn_802CC540(0);
    char* h = lbl_804A807C;
    unsigned long k = t ? *(unsigned long*)((char*)t + (*(unsigned long*)(h + 0x388) << 2)) : 0;
    void* pool = *(void**)(h + k * 0x2c + 0x3c);
    void* q = fn_800400DC(h, 0xE4, pool);
    if (q) q = fn_80285840(q);
    p40 = q;
    fn_80079810(lbl_8054DD84, p40);
    f44 = 0;
    p48 = 0;
    p4C = 0;
    f54 = 0;
    f50 = 0;
    f58 = 0;
}

// ---- WOR::~WOR (deleting when flag > 0) ----
WOR::~WOR() {
    if (p40) {
        fn_800403C4(lbl_804A807C, p40);
        p40 = 0;
    }
    fn_80025044(&list2c, -1);
    fn_80025044(&list18, -1);
    fn_80025044(&list04, -1);
}

// ---- WOR::Destroy ----
// NONMATCHING: 99.9% only the second loop's count register (target reuses n's register for it; reusing n flips c/n)
void WOR::Destroy(unsigned long p1, unsigned long p2) {
    if (!p1 || !p2) {
        if (!fn_80031E0C(this)) return;
    } else {
        if (LOA_u32_GetRefCount(this)) return;
    }
    if (p1) f58 |= 2;
    bool a;
    bool c;
    unsigned long n;
    unsigned long i;
    bool b;
    bool np1 = !p1;
    a = true;
    if (!np1 && !p2) a = false;
    b = p1 ? (p2 == 0) : false;
    c = false;
    if (np1 || !p2) c = true;
    n = list18.count;
    for (i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list18.data + i * list18.stride);
        if (o) o->v3(a, b);
    }
    if (a) fn_80025120(&list18);
    unsigned long m = list04.count;
    for (unsigned long i = 0; i < m; i++) {
        OBJ* o = *(OBJ**)((char*)list04.data + i * list04.stride);
        if (o) fn_801117E4(o, p1, 0);
    }
    fn_80025120(&list04);
    fn_80025120(&list2c);
    if (c) {
        if (lbl_8054DD84->f40B4 == (unsigned long)p40) lbl_8054DD84->f40B4 = 0;
        if (p48) {
            for (unsigned long i = 0; i < 0x100; i++) {
                char* e = p48 + i * 0x2c8;
                if (*(unsigned long*)(e + 0x40) & 1) ((unsigned long*)lbl_8054DD84)[i + 0x2180] = 0;
            }
            fn_800403C4(lbl_804A807C, p48);
            p48 = 0;
        }
        if (p4C) {
            fn_800403C4(lbl_804A807C, p4C);
            p4C = 0;
        }
    }
    if (a) delete this;
}

// ---- WOR::Reinit ----
void WOR::Reinit() {
    unsigned long i = 0;
    unsigned long n = list18.count;
    for (; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list18.data + i * list18.stride);
        if (o) {
            o->owner18 = this;
            o->v4();
        }
    }
}

// ---- WOR::Detach ----
void WOR::Detach() {
    unsigned long i = 0;
    unsigned long n = list04.count;
    for (; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list04.data + i * list04.stride);
        if (o) o->Detach();
    }
}

// ---- WOR::Apply / ApplyAlways ----
void WOR::Apply() { lbl_8054DD84->ModifierApply(&list18, this); }
void WOR::ApplyAlways() { lbl_8054DD84->ModifierApplyAlways(&list18, this); }

// ---- fn_8011C870: world loader (LOA callback): reads the world file, builds the WOR and its object lists ----
// NONMATCHING: 99.2% register numbering only (target: ver r29 above ctx r28, loop counters r24-r26); a declaration-order search of the locals reached 99.4%
extern "C" WOR* fn_8011C870(unsigned long* ctx) {
    char buf[0xA8];
    unsigned long cur, csz, loc8, loc18[6];
    unsigned long ver;
    unsigned long n2, nsec, kk, i, j;
    WOR* w;
    WOR* arr1 = 0;
    WOR* arr2;
    fn_802A26F0(buf);
    cur = fn_8003101C(lbl_8054DD80, ctx, &csz, 0, 0, -1);
    if (!cur) {
        fn_802A2720(buf, -1);
        return 0;
    }
    ver = 0;
    if (fn_8002CCDC(&cur, 2, 0, 0) == 0xC0DEC0DE) {
        ver = fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (ver > 2) {
        fn_80083024("[WORld]FAT0101: Can't load world $k%x, too recent for this LyN version (data version: %d, max supported: %d). \n", ctx[1], ver, 2);
        BAS_SetLastError("[WORld]ERR0010: World loading failed because of a data version problem. Please update your engine.");
        fn_802A2720(buf, -1);
        return 0;
    }
    unsigned long* t = fn_802CC540(0);
    char* h = lbl_804A807C;
    unsigned long k = t ? *(unsigned long*)((char*)t + (*(unsigned long*)(h + 0x388) << 2)) : 0;
    void* pool = *(void**)(h + k * 0x2c + 0x3c);
    w = (WOR*)fn_800400DC(h, 0x5c, pool);
    if (w) w = (WOR*)__ct__3WORFv(w);
    for (i = 0; i < 4; i++) {
        cur = (unsigned long)lbl_8054DD84->pu8_ViewLoad((ViD_tt_View*)buf, (unsigned char*)cur);
        if (!cur) {
            BAS_SetLastError("[WORld]ERR0010: World loading failed because of a data version problem. Please update your engine.");
            delete w;
            fn_802A2720(buf, -1);
            return 0;
        }
        if (!lbl_8054DD84->b_LoadList_HasAsync() && i == 0) {
            const MTH_tt_Matrix44* m = fn_802A2B1C(buf);
            fn_800829C0(lbl_8054DD84, 0)->SetMatrix(m);
            float f = fn_802A2B3C(buf);
            fn_802A2B44(fn_800829C0(lbl_8054DD84, 0), f);
        }
    }
    cur = fn_80137728(lbl_8054DD84, w->p40, cur, &loc8);
    if (!cur) {
        BAS_SetLastError("[WORld]ERR0010: World loading failed because of a data version problem. Please update your engine.");
        delete w;
        fn_802A2720(buf, -1);
        return 0;
    }
    if (loc8) cur = (unsigned long)w->LoadSectoFromBuffer((unsigned long*)cur);
    if (!cur) {
        BAS_SetLastError("[WORld]ERR0010: World loading failed because of a data version problem. Please update your engine.");
        delete w;
        fn_802A2720(buf, -1);
        return 0;
    }
    if (ver != 0) {
        nsec = fn_8002CCDC(&cur, 2, 0, 0);
        for (j = 0; j < nsec; j++) {
            fn_8002CE84(0, &cur, 1, 0);
            fn_8002CE84(0, &cur, 1, 0);
            fn_8002DD9C(0, &cur, 1, 0);
            if (ver > 1) fn_8002DD9C(0, &cur, 1, 0);
        }
    }
    n2 = fn_8002CCDC(&cur, 2, 0, 0);
    loc18[1] = n2;
    csz = 0;
    if (n2) {
        arr1 = (WOR*)fn_8003101C(lbl_8054DD80, loc18, &csz, 1, 0, -1);
    }
    if (!fn_80025094(&w->list18, 4, csz, 1)) {
        fn_802A2720(buf, -1);
        return 0;
    }
    w->list18.count = csz;
    kk = 0;
    for (i = 0; i < csz; i++) {
        char* rec = (char*)arr1 + i * 0xc;
        void* e = fn_80025A9C(ViD_go_Modifiers, *(unsigned long*)(rec + 8) & 0xffff, 0);
        e = e ? e : fn_80025A9C(ViD_go_Modifiers, 0x11, 0);
        ViD_Factory* fac = (ViD_Factory*)*(void**)((char*)e + 0x18);
        if (fac->create51(0, *(unsigned long*)rec, (char*)w->list18.data + kk * w->list18.stride)) kk++;
    }
    w->list18.count = kk;
    arr2 = (WOR*)fn_8003101C(lbl_8054DD80, ctx, &csz, 1, 0, -1);
    if (!fn_80025094(&w->list04, 4, csz, 1)) {
        fn_802A2720(buf, -1);
        return 0;
    }
    w->list04.count = csz;
    if (!fn_80025094(&w->list2c, 4, 0xa, 1)) {
        fn_802A2720(buf, -1);
        return 0;
    }
    kk = 0;
    for (i = 0; i < csz; i++) {
        char* rec = (char*)arr2 + i * 0xc;
        if (*(unsigned long*)(rec + 4) & 0x10000000) {
            w->list04.count--;
            continue;
        }
        fn_800312A4(*(unsigned long*)rec, (char*)w->list04.data + kk * w->list04.stride, (void*)fn_80113E74, w, 0);
        kk++;
    }
    w->f00 = ctx[1];
    fn_802A2720(buf, -1);
    return w;
}

// ---- WOR::AfterLoadingPass2 ----
void WOR::AfterLoadingPass2() {
    unsigned long n = list18.count;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list18.data + i * list18.stride);
        if (o) {
            o->f4 |= 0x40;
            o->owner18 = this;
            o->v53();
        }
    }
    unsigned long j = 0;
    unsigned long m = list04.count;
    for (; j < m; j++) {
        OBJ* o = *(OBJ**)((char*)list04.data + j * list04.stride);
        if (o) o->AfterLoadingPass2();
    }
}

// ---- WOR::ComputingPass ----
void WOR::ComputingPass() {
    unsigned long n = list18.count;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list18.data + i * list18.stride);
        if (o) {
            o->f4 |= 0x40;
            o->owner18 = this;
            o->v54();
        }
    }
    unsigned long j = 0;
    unsigned long m = list04.count;
    for (; j < m; j++) {
        OBJ* o = *(OBJ**)((char*)list04.data + j * list04.stride);
        if (o) o->ComputingPass();
    }
}

// ---- WOR::AfterReinitPass ----
void WOR::AfterReinitPass() {
    unsigned long n = list18.count;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list18.data + i * list18.stride);
        if (o) {
            o->f4 |= 0x40;
            o->owner18 = this;
            o->v55();
        }
    }
    unsigned long j = 0;
    unsigned long m = list04.count;
    for (; j < m; j++) {
        OBJ* o = *(OBJ**)((char*)list04.data + j * list04.stride);
        if (o) o->AfterReinitPass();
    }
}

// ---- WOR::ReinitObjMatrix ----
void WOR::ReinitObjMatrix() {
    for (unsigned long i = 0; i < list04.count; i++) {
        OBJ* o = *(OBJ**)((char*)list04.data + i * list04.stride);
        if (o) {
            if (lbl_8054DD84->f7140) o->f18 &= ~0x01000000u;
            else o->f18 |= 0x01000000u;
        }
    }
    unsigned long r29 = 0;
    OBJ* r28;
    OBJ* r27;
    unsigned long r26;
    while (r29 < list04.count) {
        r28 = *(OBJ**)((char*)list04.data + r29 * list04.stride);
        if (r28) {
            if (r28->f18 & 0x20000000) {
                r28->SetTickApply();
            } else if (!r28->b_SameTickApply()) {
                r26 = 0;
                for (;;) {
                    OBJHie* h = r28->hie8;
                    if (!h) break;
                    r27 = h->owner;
                    if (!r27) break;
                    if (!(r27->f18 & 0x40000000)) {
                        fn_800068C0("[ViD]ERR4014: The father of the object $k%x isn't resolved yet.\n", r28->f60);
                        break;
                    }
                    if (r27->b_SameTickApply()) break;
                    r28 = r27;
                    r26 = 1;
                }
                r28->SetTickApply();
                r28->RestoreMatrixFromInit();
                if (r26) r29--;
            }
        }
        r29++;
    }
    lbl_8054DD84->f7140 = (lbl_8054DD84->f7140 == 0);
}

// ---- WOR::AfterLoading ----
void WOR::AfterLoading() {
    if (f44) return;
    f44 = 1;
    SectoAfterLoading();
    unsigned long n = list18.count;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list18.data + i * list18.stride);
        if (o) {
            o->f4 |= 0x40;
            o->owner18 = this;
            o->v52();
        }
    }
    AfterLoadingObjects();
    unsigned long j = 0;
    unsigned long m = list04.count;
    for (; j < m; j++) {
        OBJ* o = *(OBJ**)((char*)list04.data + j * list04.stride);
        if (o) o->CleanGeometricData();
    }
    OBJ* o;
    unsigned long k = 0;
    for (; k < list04.count; k++) {
        o = *(OBJ**)((char*)list04.data + k * list04.stride);
        if (o && o->f8c) {
            fn_80025548(&list04, k--);
            fn_801117E4(o, 0, 0);
        }
    }
    ReinitObjMatrix();
}

// ---- WOR::AfterLoadingObjects ----
void WOR::AfterLoadingObjects() {
    unsigned long i = 0;
    unsigned long n = list04.count;
    for (; i < n; i++) {
        OBJ* o = *(OBJ**)((char*)list04.data + i * list04.stride);
        if (o) o->AfterLoading();
    }
}

// ---- fn_8011D2E8 / fn_8011D314 ----
extern "C" void fn_8011D2E8(WOR* w, OBJ* child) { fn_80025230(&w->list04, &child); }

extern "C" void fn_8011D314(WOR* w, OBJ* o) {
    long i = w->i_OBJListSearch(o);
    if (i != -1) fn_80025548(&w->list04, i);
}

// ---- WOR::i_OBJListSearch ----
long WOR::i_OBJListSearch(OBJ* o) {
    unsigned long n = list04.count;
    for (unsigned long i = 0; i < n; i++) {
        if (*(OBJ**)((char*)list04.data + i * list04.stride) == o) return i;
    }
    return -1;
}

// ---- fn_8011D398: script-native registration table (62 entries: function, key = (hi << 16) - 1, extra) ----
struct CB_Entry { void* fn; unsigned long key; unsigned long extra; };
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8011D398() {
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&TYPE_Fog;
        e.key = 0x2AF8FFFF;
        e.extra = 0x10;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E070;
        e.key = 0x2710FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E718;
        e.key = 0x2711FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E72C;
        e.key = 0x2712FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011ED6C;
        e.key = 0x2713FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E820;
        e.key = 0x2715FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E868;
        e.key = 0x2716FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E8AC;
        e.key = 0x2717FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E8F4;
        e.key = 0x2718FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E974;
        e.key = 0x2719FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E9BC;
        e.key = 0x271AFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EA00;
        e.key = 0x271BFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EA6C;
        e.key = 0x271CFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011ECA4;
        e.key = 0x271DFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011ED14;
        e.key = 0x271EFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E2A4;
        e.key = 0x271FFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E010;
        e.key = 0x2720FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E138;
        e.key = 0x2721FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EE84;
        e.key = 0x2722FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EFC4;
        e.key = 0x2723FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E7EC;
        e.key = 0x2724FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011F17C;
        e.key = 0x2725FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EEBC;
        e.key = 0x2726FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EFFC;
        e.key = 0x2727FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E2DC;
        e.key = 0x2728FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E680;
        e.key = 0x2729FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011F144;
        e.key = 0x272AFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011F10C;
        e.key = 0x272BFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E0D4;
        e.key = 0x272CFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E340;
        e.key = 0x272DFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E6CC;
        e.key = 0x272EFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E234;
        e.key = 0x272FFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E3A4;
        e.key = 0x2730FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E440;
        e.key = 0x2731FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011F214;
        e.key = 0x2732FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011F274;
        e.key = 0x2733FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011F318;
        e.key = 0x2734FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E4B4;
        e.key = 0x2738FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E510;
        e.key = 0x2739FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E550;
        e.key = 0x273AFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E584;
        e.key = 0x273BFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E5C4;
        e.key = 0x273CFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011E634;
        e.key = 0x273DFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EB8C;
        e.key = 0x277EFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&fn_8011EBFC;
        e.key = 0x277FFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE0FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE1FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE2FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE3FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE4FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE5FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE6FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE7FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE8FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EE9FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EEAFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EEBFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EECFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EEDFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2EEEFFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2F08FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
    {
        CB_Entry e;
        memset(&e, 0, sizeof(e));
        e.fn = (void*)&SCR_eval_KEYWORD_field;
        e.key = 0x2F09FFFF;
        fn_80025B18(lbl_804B2904, e.key, &e);
    }
}

// ---- TYPE_Fog ----
char* TYPE_Fog(unsigned long* p) {
    lbl_8054DE20 += 0x3c;
    lbl_8054DE1C[lbl_8054DE24++] = (char*)p + 4;
    return (char*)p + 0x40;
}

// ---- fn_8011E010: script native, pushes the world count ----
extern "C" char* fn_8011E010(char* pc) {
    fn_8007E434(lbl_8054DD84->count10);
    return pc + 4;
}
