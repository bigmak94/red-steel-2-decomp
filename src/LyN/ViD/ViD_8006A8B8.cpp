// ViD engine core (LyN): filter tables, modifier/object apply helpers, OBJ tick-apply flags. Packet D0169,
// main.dol 8006A8B8-8006D3F0 (part of a larger TU).
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

class OBJ;
class MDF;
class TOOarray { public: char* data; unsigned long stride; unsigned long p8; unsigned long count; };
class ViD;
class SUB;
class K3D_S;
struct BIG;

// ViD universe (lbl_8054DD84): modifier filters at +0x7288 (count +0x778C), object filters at +0x7148 (count +0x7788,
// 5 types x 0x140 bytes), sector filters at +0x7508 (count +0x7794), material filters at +0x73C8 (count +0x7790),
// apply-tick flags at +0x7140 / +0x7144, apply passes at +0x41E4 (data, stride +0x41E8, count +0x41F0; 0x40 of 0x14 each).
extern void* lbl_8054DD84;
extern unsigned short lbl_8054DE98;
extern short lbl_8054DEF8;
extern char lbl_804A807C[0x20];           // K3D heap (address taken: lis/addi)
extern float lbl_8054DBB8;                // scratch float (store/reload used to round to single)
extern void* lbl_8054E004;
extern unsigned long lbl_8054D124;
extern K3D_S* lbl_8054E178;               // K3D render root
extern void* lbl_8054DD80;
extern unsigned long lbl_8054DD50;

#define OF(o, off) (*(unsigned long*)((char*)(o) + (off)))

struct COB_Step_ { unsigned long cur, target, step; };   // value stepping toward target by at most step
struct COB_Anim_ { char p0[0xc]; COB_Step_ x, y; };
extern COB_Anim_ lbl_804B2AC8;

extern "C" void* fn_800404E8(char* heap, void* p, unsigned long n);
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" unsigned long fn_8003C0FC(const char* s);
extern "C" void fn_800CE718();
extern "C" void fn_801DFEF8(void* p);
extern "C" void fn_8022C50C();
extern "C" void fn_8022C364(void* p);
extern "C" void fn_8006F5C8(void* p);
extern "C" void fn_8027E3A4(void* root, unsigned long n);
extern "C" void fn_80025230(void* arr, void* elem);
extern "C" void fn_80025170(void* arr);
extern "C" void fn_801109FC(void* o, unsigned long a, unsigned long b);
void* SCR_b_CreateUniverse();
void SCR_ReloadGlobalLibrary();
void SCR_ApplyUniverse();

class WOR {
public:
    void Apply();
};
void LOA_ReadSwapRef(BIG* b, unsigned long n);
int STD_strncmpi(const char* a, const char* b, int n);

class K3D_S {
public:
    void EnableFrameBufferAlpha();
    void Request_SwitchBufferMode(unsigned long a, unsigned long b);
};

class SLib { public: void ReadConfig(); };
class K3D { public: void RLS_Alloc(unsigned char a, unsigned long b); };

class COB {
public:
    static void NavNodeBufferApply();
};

class ViD {
public:
    char pad_0[0x41c8];
    float m_ApplyAccum;                    // +0x41C8: time left over from the last ApplyOnePass
    char pad_41cc[0x7148 - 0x41cc];
    unsigned long m_Filters[5][16][5];
    unsigned long m_FilterCount[5];
    char pad_779c[0x8a10 - 0x779c];
    unsigned long m_SectoPass;             // +0x8A10: id of the current sector-apply pass
    char pad_8a14[0x9c18 - 0x8a14];
    unsigned long m_9c18;                  // +0x9C18: cleared at the end of the frame update
    char pad_9c1c[0x9cb4 - 0x9c1c];
    unsigned long m_CbPending1;            // +0x9CB4: object callback 0x1BFFFF pending
    unsigned long m_CbPending2;            // +0x9CB8: object callback 0x1CFFFF pending
    char pad_9cbc[4];
    SUB* m_Sub;                            // +0x9CC0
    void AddFilter(unsigned long type, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
    long b_TestFilterModifier(void* arg);
    long b_TestFilterObject(void* arg);
    long b_TestFilterMaterial(void* arg);
    long b_OBJCanApply(OBJ* o, unsigned char* out);
    void AddModifierToApplyPass(MDF* m);
    void ApplyOnePass(TOOarray& arr);
    void ReadMaskDB();
    void CallCallback(unsigned long id, void* p);
    void CallCallbackOnObjects(unsigned long id);
    void* pt_GetActiverRenderParams(unsigned long n);
    void PauseApply(long n);
    void LoadList_AsyncPost();
    void UpdateRayCastOptim();
    long b_LoadList_HasAsync();
};

class OBJ {
public:
    unsigned long u32_ModifierFindByType(unsigned short t, unsigned long n);
    void UpdateSectoApply(unsigned long flag);
    void Apply();
    void SetTickApply();
    long b_SameTickApply();
    void* pt_GetMatrixOld();
    void AskForReinit();
    void Reinit();
};

class MDF {
public:
    void CallCallback(unsigned long id, void* p);
    // vtable: the first two header words, then the virtual slots (slot 0x40 = index 14, Apply)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void Apply();
};

// ---- engine declarations used by the frame functions (defined elsewhere) ----
extern unsigned long lbl_8054DD8C, lbl_8054DD88, lbl_8054DC34;
extern float lbl_8054DBBC, lbl_8054D0D8;
extern void* lbl_8054EB00;
extern void* lbl_8054EB08;

class SUB { public: void Tick(float f); };
class SNF { public: static void OneFrame(); };
class EVE { public: static void ApplyEffects(); };
class SnP_Manager { public: static SnP_Manager* po_GetManager(); void OneFrame(); };
class LOA_NANDPreloading { public: static void Loading_OneFrame(); };

extern "C" void fn_8003D8B0();
extern "C" unsigned long fn_8002F8E4(const char* key, unsigned long* found);
extern "C" float fn_8002FA0C(const char* key, unsigned long* found);
extern "C" void fn_8003C134(char* dst, const char* src);
extern "C" void fn_8009F658(unsigned long v);
char STD_toupper(char c);
void CFG_Define(const char* s);
void CFG_UnDefine(const char* s);
void CFG_SetUserTarget(const char* s);
unsigned long CFG_GetKey(const char* s, unsigned long* found);
void CFG_ReadSwapRef();
char* CFG_GetVariable(const char* s);
extern char* lbl_8044CCE0[4];
extern char lbl_804261F8[0x400];          // config key strings
struct CmdBufs_ { char tok[0x100]; char def[0x200]; char undef[0x200]; char tgt[0x200]; char rec[0x100]; };
extern CmdBufs_ lbl_804AAED8;          // command-line buffers: token, +0x100 cfg defines, +0x300 undefs, +0x500 target, +0x700 record
extern unsigned long lbl_8054D170;
extern unsigned long lbl_8054D160;
extern unsigned long lbl_8054DDF8;
extern float lbl_8054E110;
extern unsigned short lbl_8054D1E0;
void IO_Update();
extern "C" void fn_80024DF4();
extern "C" void fn_800FEC14();
extern "C" void fn_801B7008(void* p, unsigned long n);
extern "C" void* fn_801A7D8C();
extern "C" void fn_801A7D28(void* obj);
extern "C" void* fn_801B0F9C();
extern "C" void fn_801B1080(void* mgr);
void SCR_ComUpdate();
extern "C" void* fn_8038FAE0();
extern "C" void fn_800798D4(void* o, unsigned long a, unsigned long b);
extern "C" void fn_8006E08C(void* o, unsigned long n);
extern "C" void fn_802821EC(void* p);
extern "C" void fn_80024EBC();
extern "C" void* fn_8003E6DC();
extern "C" void fn_80067790(void* preloader);
extern "C" int fn_80270184();
extern "C" int DVDGetDriveStatus();
extern "C" int fn_801114D4(void* e);
extern "C" void fn_801117E4(void* e, unsigned long a, unsigned long b);
extern "C" void fn_80025548(void* arr, unsigned long idx);
extern "C" void fn_80025028(void* arr);
extern "C" void fn_80025094(void* arr, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80025120(void* arr);
extern "C" void fn_80025044(void* arr, long n);
extern "C" void fn_80111550(void* e);
extern "C" void fn_8006D3F0(void* self);
extern "C" void fn_8006D3BC(void* o);
extern "C" void* fn_8006D108(void* o, unsigned long a, unsigned long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void STR2_Update(float f);

// ---- 8006A8B8: release a 0xC-byte record (freed when the flag is positive) ----
struct ViD_Rec_ { void* p0; unsigned long p4; unsigned long p8; };
// NONMATCHING: 92.0% the target saves r30/r31 with two stw (not stmw): it is a compiler-generated destructor
// (this, short delete-flag) of a 0xC-byte buffer class; logic matches. It belongs to the LOA file-layer unit
// (file/file_800683C4.cpp registers it with __register_global_object), which is compiled for speed: with
// `#pragma optimize_for_size off` around it this is [OK] (164 bytes). Left without the pragma here; the real fix is to
// move it into file_800683C4.cpp.
extern "C" ViD_Rec_* fn_8006A8B8(ViD_Rec_* p, long flags) {
    if (p) {
        if (p->p8) {
            if (p->p4) p->p4 = 0;
            p->p0 = fn_800404E8(lbl_804A807C, p->p0, 0);
            p->p8 = 0;
        }
        p->p0 = 0;
        if ((short)flags > 0) fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// ---- 8006B8F0: consume a case-insensitive prefix from a string pointer ----
extern "C" long fn_8006B8F0(char** pp, const char* s) {
    long n = (long)fn_8003C0FC(s);
    if (STD_strncmpi(*pp, s, (int)n) == 0) {
        *pp = *pp + n;
        return 1;
    }
    return 0;
}

// ---- 8006B958: engine init (universe, libraries, K3D and mask setup) ----
extern "C" void fn_8006B958(void** out) {
    fn_800CE718();
    void* u = SCR_b_CreateUniverse();
    if (out) *(void**)out = u;
    SCR_ReloadGlobalLibrary();
    fn_801DFEF8(lbl_8054E004);
    fn_8027E3A4(lbl_8054E178, lbl_8054D124 << 10);
    LOA_ReadSwapRef((BIG*)lbl_8054DD80, lbl_8054DD50);
    fn_8022C50C();
    fn_8022C364(lbl_8054DD80);
    fn_8006F5C8(lbl_8054DD84);
    ((ViD*)lbl_8054DD84)->ReadMaskDB();
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x890) != 0) lbl_8054E178->EnableFrameBufferAlpha();
}

// ---- 8006BFE0 ViD::AddFilter: append a 5-word record to the filter table of type (type & 0xFFFF) ----
void ViD::AddFilter(unsigned long type, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    unsigned short t = (unsigned short)type;
    if (t < 5) {
        unsigned long n = m_FilterCount[t];
        m_Filters[t][n][0] = type;
        m_Filters[t][n][1] = a;
        m_Filters[t][n][2] = b;
        m_Filters[t][n][3] = c;
        m_Filters[t][n][4] = d;
        m_FilterCount[t] = m_FilterCount[t] + 1;
    }
}

// ---- 8006C02C: clear the five filter counts and the filter flag ----
extern "C" void fn_8006C02C(char* self) {
    for (int i = 0; i < 5; i++) *(unsigned long*)(self + 0x7788 + i * 4) = 0;
    lbl_8054DE98 = 0;
}

// ---- 8006C058 ViD::b_TestFilterModifier: every modifier filter entry must accept the arg ----
// Modifier as seen by the filter test: type at +0xA, sub-type at +0xC, virtual filter test in slot 8 (+0x28).
class MDF_Filter_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual long b_TestFilter(unsigned long a, unsigned long b, unsigned long c);
    char p4[6];
    unsigned short type;
    unsigned short subType;
};

long ViD::b_TestFilterModifier(void* arg) {
    if (OF(this, 0x778c) == 0) return 1;
    MDF_Filter_* a = (MDF_Filter_*)arg;
    for (unsigned long i = 0; i < OF(this, 0x778c); i++) {
        unsigned long* e = (unsigned long*)((char*)this + 0x7288 + i * 0x14);
        switch (e[0]) {
        case 0x50001:
            if (e[1] == a->type && a->b_TestFilter(e[2], e[3], e[4])) break;
            return 0;
        case 0x40001:
            if (e[4] == a->type) break;
            /* fall through */
        case 0x30001:
            if (e[3] == a->type) break;
            /* fall through */
        case 0x20001:
            if (e[2] == a->type) break;
            /* fall through */
        case 0x10001:
            if (e[1] == a->type) break;
            /* fall through */
        case 0x90001:
            if (a->subType == e[1]) break;
            return 0;
        default:
            break;
        }
    }
    return 1;
}

// ---- 8006C1A8: unused stub-like test (always accepts) ----
extern "C" unsigned long fn_8006C1A8(unsigned long, unsigned long, unsigned long) {
    return 0;
}

// ---- 8006C1B0 ViD::b_TestFilterObject: object flags/modifier tests against the object filter table ----
long ViD::b_TestFilterObject(void* arg) {
    if (OF(this, 0x7788) == 0) return 1;
    char* o = (char*)arg;
    for (unsigned long i = 0; i < OF(this, 0x7788); i++) {
        unsigned long* e = (unsigned long*)((char*)this + 0x7148 + i * 0x14);
        unsigned long w1 = e[1], w2 = e[2], w3 = e[3], w4 = e[4];
        switch (e[0]) {
        case 0x40000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w4, 0xFFFFFFFF) != 0xFFFFFFFF) break;
            /* fall through */
        case 0x30000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w3, 0xFFFFFFFF) != 0xFFFFFFFF) break;
            /* fall through */
        case 0x20000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w2, 0xFFFFFFFF) != 0xFFFFFFFF) break;
            /* fall through */
        case 0x10000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w1, 0xFFFFFFFF) != 0xFFFFFFFF) break;
            return 0;
        case 0x100000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w4, 0xFFFFFFFF) == 0xFFFFFFFF) break;
            /* fall through */
        case 0xf0000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w3, 0xFFFFFFFF) == 0xFFFFFFFF) break;
            /* fall through */
        case 0xe0000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w2, 0xFFFFFFFF) == 0xFFFFFFFF) break;
            /* fall through */
        case 0xd0000:
            if (((OBJ*)o)->u32_ModifierFindByType((unsigned short)w1, 0xFFFFFFFF) == 0xFFFFFFFF) break;
            return 0;
        case 0x50000:
            if (OF(o, 0x24) & w2) return 0;
            if (OF(o, 0x24) & w1) break;
            if (w1 == 0xFFFFFFFF) break;
            return 0;
        case 0x60000:
            if (OF(o, 0x24) == w1) break;
            return 0;
        case 0x70000:
            if (OF(o, 0x18) & w2) return 0;
            if (OF(o, 0x18) & w1) break;
            if (w1 == 0xFFFFFFFF) break;
            return 0;
        case 0x80000:
            if (OF(o, 0x14) & w2) return 0;
            if (OF(o, 0x14) & w1) break;
            if (w1 == 0xFFFFFFFF) break;
            return 0;
        case 0xc0000:
            if (o == (char*)w4) return 0;
            /* fall through */
        case 0xb0000:
            if (o == (char*)w3) return 0;
            /* fall through */
        case 0xa0000:
            if (o == (char*)w2) return 0;
            /* fall through */
        case 0x90000:
            if (o == (char*)w1) return 0;
            break;
        default:
            break;
        }
    }
    return 1;
}

// ---- 8006C518: sector filter test against the object's flags word (+0x10 of the arg) ----
extern "C" long fn_8006C518(char* self, char* arg) {
    unsigned long count = OF(self, 0x7794);
    if (count == 0) return 1;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long* e = (unsigned long*)(self + 0x7508 + i * 0x14);
        if (e[0] == 0x10003) {
            if (e[1] != 0xFFFFFFFF && (OF(arg, 0x10) & e[1]) == 0) return 0;
            if (OF(arg, 0x10) & e[2]) return 0;
        }
    }
    return 1;
}

// ---- 8006C5A4 ViD::b_TestFilterMaterial: material filter test against the arg's u16 at +0 ----
long ViD::b_TestFilterMaterial(void* arg) {
    unsigned long count = OF(this, 0x7790);
    if (count == 0) return 1;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long* e = (unsigned long*)((char*)this + 0x73c8 + i * 0x14);
        if (e[0] == 0x10002) {
            unsigned short a0 = *(unsigned short*)arg;
            if ((a0 & e[1]) == 0 || (a0 & e[2])) return 0;
        }
    }
    return 1;
}

// ---- 8006C618 CobFrame: step the two COB animation values toward their targets ----
inline __attribute__((always_inline)) void COB_Step(COB_Step_* s) {
    unsigned long diff = s->target - s->cur;
    if (diff < s->step) s->cur = s->cur + diff;
    else s->cur = s->cur + s->step;
}
void CobFrame() {
    COB_Step(&lbl_804B2AC8.x);
    COB_Step(&lbl_804B2AC8.y);
    lbl_8054DEF8 = 0;
    COB::NavNodeBufferApply();
}

// ---- 8006C68C ViD::b_OBJCanApply: may this object take part in the apply pass (sets the sector/apply bits) ----
// Object word +0x1C: sector-apply cache (low 28 bits = ViD sector pass id, bit 28 valid, bit 29 can apply).
struct OBJ_CA_ { char p0[0x1c]; unsigned long sect; };
long ViD::b_OBJCanApply(OBJ* o, unsigned char*) {
    char* ob = (char*)o;
    unsigned long f18 = OF(ob, 0x18);
    unsigned long f14 = OF(ob, 0x14);
    long r5 = 1;
    if (f18 & 0x300100) return 0;
    if (f18 & 0x04000000) return 0;
    if (OF(this, 0x8a04) == 0 && !(f14 & 0x40000)) {
        if ((OF(ob, 0x1c) & 0x0FFFFFFF) == OF(this, 0x8a10) && (OF(ob, 0x1c) & 0x10000000)) {
            r5 = OF(ob, 0x1c) & 0x20000000;
        } else {
            char* uni = (char*)lbl_8054DD84;
            for (int k = 0; k < 8; k++) {
                unsigned short id = *(unsigned short*)(ob + 0x64 + 2 * k);
                if (id == 0) continue;
                char* p = *(char**)(uni + id * 4 + 0x8600);
                if (!p) continue;
                r5 = 0;
                char* sec = *(char**)(p + 0x48) + id * 0x2c8;
                if (OF(sec, 0x244) == 0) continue;
                if (*(unsigned char*)(sec + 0x248) != 0) continue;
                r5 = 1;
                break;
            }
            OBJ_CA_* oc = (OBJ_CA_*)ob;
            oc->sect = (oc->sect | 0x10000000) & 0xF0000000;
            oc->sect |= m_SectoPass;
            if (r5 == 0) oc->sect &= ~0x20000000ul;
            else oc->sect |= 0x20000000;
        }
    }
    long res = 0;
    if (r5 == 0) {
        if (!(f18 & 0x10000)) ((OBJ*)ob)->UpdateSectoApply(0);
    } else {
        if (f18 & 0x10000) ((OBJ*)ob)->UpdateSectoApply(1);
        res = (OF(ob, 0x14) & 0x400) != 0;
    }
    return res;
}

// ---- 8006C830 ViD::AddModifierToApplyPass: push a modifier onto the apply-pass table at +0x41B0 ----
void ViD::AddModifierToApplyPass(MDF* m) {
    MDF* tmp = m;
    fn_80025230((char*)this + 0x41b0, &tmp);
}

// ---- 8006C85C ViD::ApplyOnePass: run the modifier list of one pass, with the per-frame time accumulator ----
// NONMATCHING: 98.0% hoisting order of the 1e-7 constant vs the callback-id lis (logic verified)
// The frame dt global (lbl_8054DBB8) is re-read in the source; CW forwards it from the stores (frsp copies).
void ViD::ApplyOnePass(TOOarray& arr) {
    unsigned long n;
    float zero, acc, dt;
    unsigned long i;
    MDF* elem;
    unsigned long k;
    n = arr.count;
    if (n == 0) return;
    dt = *(float*)((char*)lbl_8054DD84 + 0x41c4);
    if (dt < 0.0001f) dt = lbl_8054DBB8;
    acc = 0.0f;
    k = 0;
    zero = acc;
    while (acc + dt - 0.0000001f < lbl_8054DBB8 + m_ApplyAccum) {
        for (i = 0; i < n; i++) {
            elem = *(MDF**)(arr.data + i * arr.stride);
            float old = lbl_8054DBB8;
            lbl_8054DBB8 = dt;
            elem->CallCallback(0x1FFFF, 0);
            elem->Apply();
            if (OF(elem, 4) & 2) elem->CallCallback(0x2FFFF, 0);
            lbl_8054DBB8 = old;
        }
        k++;
        acc += dt;
        if (k >= OF(lbl_8054DD84, 0x41cc) || zero == lbl_8054DBB8) {
            fn_80025170(&arr);
            m_ApplyAccum = 0.0f;
            return;
        }
    }
    m_ApplyAccum = (lbl_8054DBB8 + m_ApplyAccum) - acc;
    fn_80025170(&arr);
}

// ---- 8006CA18: empty virtual apply (MDF::Apply in the base) ----
extern "C" void fn_8006CA18() {}

// ---- 8006CA1C ViD::Apply: apply the WOR list, then every apply pass (tick-flag toggled at the end) ----
// NONMATCHING: 97.1% register allocation of the loop locals (k/off/e/i/n/obj), and the target does not set up the
// unused 2nd argument of b_OBJCanApply (no `li r5`; an uninitialised local gives `mr r5,r31`, `0` gives `li r5,0`); logic verified
extern "C" void fn_8006CA1C(void* vself) {
    char* self = (char*)vself;
    unsigned long k;
    char* e;
    unsigned long i;
    unsigned long n;
    OBJ* obj;
    char* nx;
    long b;
    long a;
    if (OF(self, 4) & 1) SCR_ApplyUniverse();
    for (k = 0; k < OF(self, 0x10); k++) {
        void* w = *(void**)(self + 0x18 + k * 4);
        if (w) ((WOR*)w)->Apply();
    }
    for (k = 0; k < 0x40; k++) {
        e = self + k * 0x14;
        n = OF(e, 0x41f0);
        for (i = 0; i < n; i++) {
            obj = *(OBJ**)(*(char**)(e + 0x41e4) + i * OF(e, 0x41e8));
            if (!obj->b_SameTickApply()) {
                a = 0;
                for (;;) {
                    char* q = *(char**)((char*)obj + 0x8c);
                    if (!q) break;
                    nx = *(char**)(q + 0x18);
                    if (!nx) break;
                    if (((OBJ*)nx)->b_SameTickApply()) break;
                    obj = (OBJ*)nx;
                    a = 1;
                }
                b = 0;
                for (;;) {
                    char* q = *(char**)((char*)obj + 0x8);
                    if (!q) break;
                    nx = *(char**)(q + 0x4);
                    if (!nx) break;
                    if (((OBJ*)nx)->b_SameTickApply()) break;
                    if (*(char**)(nx + 0x8c) != *(char**)((char*)obj + 0x8c)) break;
                    obj = (OBJ*)nx;
                    b = 1;
                }
                obj->SetTickApply();
                if (((ViD*)self)->b_OBJCanApply(obj, 0)) {   // the target leaves r5 unset (unused argument)
                    unsigned char before = *((unsigned char*)obj + 0x28);
                    obj->Apply();
                    if (!b && !a && before != *((unsigned char*)obj + 0x28)) i--;
                }
                if (b || a) i--;
            }
        }
    }
    OF(self, 0x7140) = (OF(self, 0x7140) == 0);
}

// ---- 8006CBCC OBJ::b_SameTickApply: 1 when the object's tick flags already match the ViD tick state ----
long OBJ::b_SameTickApply() {
    unsigned long f6 = OF(this, 0x18);
    if (f6 & 0x40000) return 0;
    long r = 1;
    long a = (OF(lbl_8054DD84, 0x7140) != 0 && (f6 & 0x01000000));
    if (!a) {
        long t = (OF(lbl_8054DD84, 0x7140) != 0 || (f6 & 0x01000000));
        if (t) r = 0;
    }
    return r;
}

// ---- 8006CC40 OBJ::SetTickApply: copy the ViD tick state into the object's flags (bit 24) ----
void OBJ::SetTickApply() {
    unsigned long f = OF(this, 0x18) & ~0x40000ul;
    OF(this, 0x18) = f;
    if (OF(lbl_8054DD84, 0x7140) != 0) OF(this, 0x18) = f | 0x01000000;
    else OF(this, 0x18) = f & ~0x01000000ul;
}

// ---- 8006CC74: refresh the sector state of every object in the 0x40 apply passes ----
extern "C" void fn_8006CC74(char* self) {
    unsigned long off;
    char* e;
    unsigned long k;
    unsigned long i;
    unsigned long n;
    for (k = 0, off = 0; k < 0x40; k++, off += 0x14) {
        e = self + off;
        n = OF(e, 0x41f0);
        for (i = 0; i < n; i++) {
            char* data = *(char**)(e + 0x41e4);
            OBJ* obj = *(OBJ**)(data + i * OF(e, 0x41e8));
            if (OF(obj, 0x14) & 0x8) {
                obj->UpdateSectoApply(0);
                obj->UpdateSectoApply(1);
            }
        }
    }
}

// Call interfaces for the engine objects the frame update drives through their vtables (slot N at 8 + 4*N). They are
// never constructed, so no vtable is emitted.
class K3D_Vt {
public:
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4(); virtual void k5();
    virtual void k6();
    virtual void SetState(unsigned long id, void* v);        // slot 7 (+0x24)
    virtual void k8(); virtual void k9(); virtual void k10(); virtual void k11(); virtual void k12(); virtual void k13();
    virtual void k14(); virtual void k15(); virtual void k16(); virtual void k17(); virtual void k18(); virtual void k19();
    virtual void FrameEnd();                                  // slot 20 (+0x58)
};
class SND_Vt {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual unsigned long GetState();                         // slot 11 (+0x34)
    virtual void s12(); virtual void s13();
    virtual void Update(unsigned long a);                     // slot 14 (+0x40)
};
class TIM_Vt {
public:
    virtual void t0();
    virtual void SetTime(float f);                            // slot 1 (+0xC)
};

// ---- 8006CD08: per-frame ViD update (callbacks, apply passes, render params, deferred object refresh) ----
// NONMATCHING: 99.0% register numbering only: self/flag are r31/r30 (target r30/r31), the two globals tested at the end
// are loaded r3/r4 (target r4/r3)
extern "C" void fn_8006CD08(void* vself) {
    unsigned long flag;
    char* self = (char*)vself;
    ViD* v = (ViD*)vself;
    flag = 0;
    fn_8003D8B0();
    IO_Update();
    OF(self, 0x77a0) = 1;
    if (OF(self, 0x779c)) {
        fn_8006D3F0(self);
        OF(self, 0x779c) = 0;
        flag = 1;
    }
    fn_80024DF4();
    lbl_8054DD88 = lbl_8054DD8C;
    SnP_Manager::po_GetManager()->OneFrame();
    CobFrame();
    fn_800FEC14();
    ((K3D_Vt*)lbl_8054E178)->FrameEnd();
    fn_801B7008(lbl_8054E004, 1);
    fn_801A7D28(fn_801A7D8C());
    fn_801B1080(fn_801B0F9C());
    SCR_ComUpdate();
    if (v->m_CbPending1) {
        ((ViD*)self)->CallCallbackOnObjects(0x1BFFFF);
        v->m_CbPending1 = 0;
        flag = 1;
    }
    if (v->m_CbPending2) {
        ((ViD*)self)->CallCallbackOnObjects(0x1CFFFF);
        v->m_CbPending2 = 0;
    }
    ((ViD*)self)->CallCallback(2, 0);
    fn_8006CA1C(self);
    SNF::OneFrame();
    TOOarray& pass = *(TOOarray*)(self + 0x41b0);
    ((ViD*)self)->ApplyOnePass(pass);
    ((ViD*)self)->CallCallback(3, 0);
    ((ViD*)self)->CallCallback(4, 0);
    ((ViD*)self)->CallCallback(1, 0);
    EVE::ApplyEffects();
    v->m_Sub->Tick(lbl_8054DBB8);
    ((TIM_Vt*)fn_8038FAE0())->SetTime(lbl_8054DBBC * lbl_8054D0D8);
    lbl_8054DD88 = 0;
    ((ViD*)self)->UpdateRayCastOptim();
    ((SND_Vt*)lbl_8054E004)->Update(1);
    void* b08;
    void* b00;
    b00 = lbl_8054EB00;
    b08 = lbl_8054EB08;
    if (!(b00 && OF(b00, 4)) && !(b08 && OF(b08, 4))) {
        if (flag == 0) {
            fn_800798D4(self, 0, 1);
        } else {
            void* p = ((ViD*)self)->pt_GetActiverRenderParams(1);
            ((K3D_Vt*)lbl_8054E178)->SetState(0x10, (void*)OF(p, 4));
        }
    }
    STR2_Update(lbl_8054DBB8);
    for (unsigned long i = 0; i < OF(self, 0x411c); i++) {
        char* e = *(char**)(*(char**)(self + 0x4110) + i * OF(self, 0x4114));
        // the binary tests ((e->0x14 & 0x400) | 8) != 0, which is always true
        if (((OF(e, 0x14) & 0x400) | 0x8) != 0) {
            unsigned long f = OF(e, 0x10);
            if (f & 0x1000) {
                OF(e, 0x10) = f & ~0x1000ul;
            } else {
                flag = (unsigned long)fn_8006D108(e, 1, 1);
                void* old = ((OBJ*)e)->pt_GetMatrixOld();
                if (old != (void*)flag) memcpy(old, (void*)flag, 0x90);
            }
        }
    }
    for (unsigned long i = 0; i < OF(self, 0x40dc); i++) {
        char* e = *(char**)(*(char**)(self + 0x40d0) + i * OF(self, 0x40d4));
        if (*(unsigned short*)(e + 0x76) == 0) {
            if (fn_801114D4(e)) {
                fn_801117E4(e, 0, 0);
                fn_80025548(self + 0x40d0, i);
                i--;
            }
        } else {
            *(unsigned short*)(e + 0x76) -= 1;
        }
    }
    if (lbl_8054DC34 == 0 && !((ViD*)lbl_8054DD84)->b_LoadList_HasAsync() && DVDGetDriveStatus() == 0) {
        unsigned long st = ((SND_Vt*)lbl_8054E004)->GetState();
        if (st <= 0x19 && fn_80270184() == 0) {
            fn_80067790(fn_8003E6DC());
        }
    }
    fn_8003E6DC();
    LOA_NANDPreloading::Loading_OneFrame();
    ((ViD*)self)->LoadList_AsyncPost();
    if (OF(self, 0x77a4)) {
        ((ViD*)self)->PauseApply(OF(self, 0x77a4) - 1);
        OF(self, 0x77a4) = 0;
    }
    if (OF(self, 0x77a8)) {
        fn_8006E08C(self, OF(self, 0x77a8) - 1);
        OF(self, 0x77a8) = 0;
    }
    fn_802821EC(lbl_8054E178);
    fn_80024EBC();
    OF(self, 0x77a0) = 0;
    v->m_9c18 = 0;
}

// ---- 8006D108: return the object's first word; first refreshes its matrix when flagged (bit 27) and asked ----
extern "C" void* fn_8006D108(void* o, unsigned long x, unsigned long flag) {
    if (flag != 0 && (OF(o, 0x18) & 0x08000000)) fn_801109FC(o, x, 1);
    return *(void**)o;
}

// ---- 8006D154: rebuild the ViD object lists (queue, release, re-tick) and toggle the two state flags ----
struct ViD_List_ { char* data; unsigned long stride; unsigned long p8; unsigned long count; unsigned long p10; };

extern "C" void fn_8006D154(void* vself) {
    char* self = (char*)vself;
    char* e;
    ViD_List_ L;
    fn_80025028(&L);
    fn_80025170((char*)lbl_8054DD84 + 0x4138);
    fn_80025094(&L, 4, 10, 0);
    for (unsigned long i = 0; i < OF(self, 0x40c8); i++) {
        e = *(char**)(*(char**)(self + 0x40bc) + i * OF(self, 0x40c0));
        if (e && OF(e, 0x8c) == 0) {
            unsigned long f = OF(e, 0x18);
            if ((f & 0x10000000) && !(f & 0x4) && !(f & 0x20000000)) {
                fn_80025230(&L, &e);
            }
        }
    }
    for (unsigned long i = 0; i < L.count; i++) {
        e = *(char**)(L.data + i * L.stride);
        if (e) fn_801117E4(e, 0, 0);
    }
    fn_80025120(&L);
    for (unsigned long i = 0; i < OF(self, 0x40c8); i++) {
        e = *(char**)(*(char**)(self + 0x40bc) + i * OF(self, 0x40c0));
        if (e && OF(e, 0x8c) == 0) {
            unsigned long f = OF(e, 0x18);
            if (f & 0x4) {
                ((OBJ*)e)->SetTickApply();
                fn_8006D3BC(e);
                OF(e, 0x18) &= ~0x4ul;
            } else if (f & 0x20000000) {
                ((OBJ*)e)->SetTickApply();
                fn_8006D3BC(e);
            } else {
                ((OBJ*)e)->AskForReinit();
            }
        }
    }
    for (unsigned long i = 0; i < OF(lbl_8054DD84, 0x4144); i++) {
        char* g = (char*)lbl_8054DD84;
        e = *(char**)(*(char**)(g + 0x4138) + i * OF(g, 0x413c));
        if (e && (OF(e, 0x18) & 0x10)) {
            ((OBJ*)e)->SetTickApply();
            fn_8006D3BC(e);
            ((OBJ*)e)->Reinit();
        }
    }
    for (unsigned long i = 0; i < OF(lbl_8054DD84, 0x4144); i++) {
        char* g = (char*)lbl_8054DD84;
        e = *(char**)(*(char**)(g + 0x4138) + i * OF(g, 0x413c));
        if (e) fn_80111550(e);
    }
    fn_80025170((char*)lbl_8054DD84 + 0x4138);
    OF(self, 0x7140) = (OF(self, 0x7140) == 0);
    OF(self, 0x7144) = (OF(self, 0x7144) == 0);
    fn_80025044(&L, -1);
}

// ---- 8006D3BC: set or clear the object's bit 9 (0x00200000... see body) from the ViD flag at +0x7144 ----
extern "C" void fn_8006D3BC(void* vo) {
    unsigned long f = OF(vo, 0x18) & ~0x00080000ul;
    OF(vo, 0x18) = f;
    if (OF(lbl_8054DD84, 0x7144) != 0) OF(vo, 0x18) = f | 0x02000000;
    else OF(vo, 0x18) = f & ~0x02000000ul;
}

// ---- 8006B9EC: read the ViD / K3D / SCR configuration keys (defines, overrides and tuning values) ----
// Call interface of the object returned by fn_8038FAE0 (slot N at 8 + 4*N); never constructed, no vtable is emitted.
class CFG_Vt {
public:
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7(); virtual void c8(); virtual void c9(); virtual void c10(); virtual void c11(); virtual void c12(); virtual void c13(); virtual void c14(); virtual void c15(); virtual void c16(); virtual void c17(); virtual void c18(); virtual void c19(); virtual void c20(); virtual void c21(); virtual void c22(); virtual void c23(); virtual void c24(); virtual void c25(); virtual void c26(); virtual void c27(); virtual void c28(); virtual void c29(); virtual void c30(); virtual void c31(); virtual void c32(); virtual void c33(); virtual void c34(); virtual void c35(); virtual void c36(); virtual void c37(); virtual void c38(); virtual void c39(); virtual void c40(); virtual void c41(); virtual void c42(); virtual void c43(); virtual void c44(); virtual void c45(); virtual void c46(); virtual void c47(); virtual void c48(); virtual void c49(); 
    virtual void SetStringB(char* s);       // slot 50 (+0xD0)
    virtual void SetStringA(char* s);       // slot 51 (+0xD4)
};
#define CFGKEY(off) ((const char*)(K + (off)))
extern "C" void fn_8006B9EC() {
    char* K = (char*)lbl_804261F8;
    char* B = (char*)&lbl_804AAED8;
    unsigned long found, found2;
    char buf[4];
    fn_8003C134(buf, lbl_8044CCE0[lbl_8054D170]);
    for (unsigned long i = 0; i < fn_8003C0FC(buf); i++) buf[i] = STD_toupper(buf[i]);
    CFG_Define(buf);
    {
        char* p = B + 0x100;
        char* seg = p;
        if (p && *p) {
            for (; *p; p++) {
                if (*p == ';') {
                    *p = 0;
                    CFG_Define(seg);
                    seg = p + 1;
                }
            }
        }
    }
    {
        char* p = B + 0x300;
        char* seg = p;
        if (p && *p) {
            for (; *p; p++) {
                if (*p == ';') {
                    *p = 0;
                    CFG_UnDefine(seg);
                    seg = p + 1;
                }
            }
        }
    }
    if (B[0x500]) CFG_SetUserTarget(B + 0x500);
    ((SLib*)lbl_8054E004)->ReadConfig();


    unsigned long v = fn_8002F8E4(CFGKEY(0x180), &found);
    lbl_8054D160 = found ? v : 500000;
    fn_8002F8E4(CFGKEY(0x198), &found);
    lbl_8054DDF8 = (found != 0);
    float fv = fn_8002FA0C(CFGKEY(0x1b0), &found);
    *(float*)(((char*)lbl_8054DD84) + 0x41c4) = found ? fv : 0.0f;
    v = fn_8002F8E4(CFGKEY(0x1c0), &found);
    OF(lbl_8054DD84, 0x41cc) = found ? v : 4;
    v = fn_8002F8E4(CFGKEY(0x1d8), &found);
    lbl_8054D124 = found ? v : 0x20000;
    v = fn_8002F8E4(CFGKEY(0x1f0), &found);
    if (found) *(unsigned char*)(((char*)lbl_8054E178) + 0xbe) = (unsigned char)v;
    v = fn_8002F8E4(CFGKEY(0x208), &found);
    if (found) OF(((char*)lbl_8054E178), 0x94) = v;
    v = fn_8002F8E4(CFGKEY(0x220), &found);
    OF(((char*)lbl_8054E178), 0x90) = (found && v != 0);
    v = fn_8002F8E4(CFGKEY(0x238), &found);
    OF(((char*)lbl_8054E178), 0xa8) = (found && v != 0);
    lbl_8054E110 = fn_8002FA0C(CFGKEY(0x24c), &found);
    v = fn_8002F8E4(CFGKEY(0x260), &found);
    if (found) *(unsigned char*)(((char*)lbl_8054E178) + 0xbf) = (unsigned char)v;
    else *(unsigned char*)(((char*)lbl_8054E178) + 0xbf) = 1;
    v = fn_8002F8E4(CFGKEY(0x280), &found);
    if (found) *(unsigned char*)(((char*)lbl_8054E178) + 0xc0) = (unsigned char)v;
    else *(unsigned char*)(((char*)lbl_8054E178) + 0xc0) = 0;
    v = fn_8002F8E4(CFGKEY(0x2a0), &found);
    if (found) OF(((char*)lbl_8054E178), 0x860) = (v != 0);
    else OF(((char*)lbl_8054E178), 0x860) = 0;
    v = fn_8002F8E4(CFGKEY(0x2b8), &found);
    if (found) OF(((char*)lbl_8054E178), 0x890) = (v != 0);
    v = fn_8002F8E4(CFGKEY(0x2d0), &found);
    if (found) OF(((char*)lbl_8054E178), 0xf8) = v;
    else OF(((char*)lbl_8054E178), 0xf8) = 7;
    unsigned long v2ec = fn_8002F8E4(CFGKEY(0x2ec), &found);
    unsigned long v304 = fn_8002F8E4(CFGKEY(0x304), &found2);
    if (found && v2ec != 0) ((K3D*)lbl_8054E178)->RLS_Alloc((unsigned char)v2ec, (found2 == 0) || (v304 != 0));
    else ((K3D*)lbl_8054E178)->RLS_Alloc(1, (found2 == 0) || (v304 != 0));
    v = fn_8002F8E4(CFGKEY(0x320), &found);
    if (found) {
        OF(lbl_8054DD84, 0x9cbc) = (v != 0);
        OF(((char*)lbl_8054E178), 0x19e6c) = (v != 0);
    } else {
        OF(lbl_8054DD84, 0x9cbc) = 0;
        OF(((char*)lbl_8054E178), 0x19e6c) = 0;
    }
    v = fn_8002F8E4(CFGKEY(0x334), &found);
    if (found) OF(((char*)lbl_8054E178), 0x19e70) = (v != 0);
    else OF(((char*)lbl_8054E178), 0x19e70) = 0;
    v = CFG_GetKey(CFGKEY(0x348), &found);
    if (found) lbl_8054DD50 = v;
    else CFG_ReadSwapRef();
    v = fn_8002F8E4(CFGKEY(0x358), &found);
    if (found) ((K3D_S*)lbl_8054E178)->Request_SwitchBufferMode(v, 1);
    {
        char* sv = CFG_GetVariable(CFGKEY(0x368));
        if (sv && *sv) {
            ((CFG_Vt*)fn_8038FAE0())->SetStringA(sv);
        }
    }
    {
        char* sv = CFG_GetVariable(CFGKEY(0x380));
        if (sv && *sv) {
            ((CFG_Vt*)fn_8038FAE0())->SetStringB(sv);
        }
    }
    v = fn_8002F8E4(CFGKEY(0x398), &found);
    if (found) lbl_8054D1E0 = (unsigned short)v;
    v = fn_8002F8E4(CFGKEY(0x3ac), &found);
    if (found) fn_8009F658(v);
    else fn_8009F658(1);
}

// ---- 8006A95C: command-line option tokenizer ("/mem", "/res", "/vsync", "/binload", "/inputfile"...) ----
int STD_strncmp(const char* a, const char* b, int n);
int STD_atoi(const char* s);
extern "C" void fn_800068C0(const char* s, ...);
extern char* lbl_8044CCE0[4];
extern char lbl_80449C10[0x100];
extern char lbl_8044A010[0x100];
extern char lbl_804A0F70[0x100];
extern "C" void fn_8003C134(char* dst, const char* src);
extern int lbl_8054D110, lbl_8054D114, lbl_8054D118, lbl_8054D11C, lbl_8054D120, lbl_8054D12C, lbl_8054D128;
extern int lbl_8054D0E8;
extern int lbl_8054DD58, lbl_8054DD5C, lbl_8054DD2C, lbl_8054DD30, lbl_8054DD34, lbl_8054DD38, lbl_8054DD3C;
extern int lbl_8054DD48, lbl_8054DD4C, lbl_8054DD40, lbl_8054DD44, lbl_8054DD54, lbl_8054DD74, lbl_8054DD70;
extern int lbl_8054DD78, lbl_8054DD64, lbl_8054DD60, lbl_8054DD68, lbl_8054DD6C, lbl_8054DB68;
extern int lbl_8054DC18, lbl_8054DC1C;
extern char lbl_8054DD7C[2];
extern char* lbl_8054DD28;

#define A95_ISDIGIT(c) ((unsigned char)((c) - '0') <= 9)
#define A95_ISHEXUP(c) ((unsigned char)((c) - 'A') <= 5)
#define A95_HEX(var)                                                       \
    num[0] = STD_toupper(*sp8++);                                          \
    if (A95_ISDIGIT(num[0])) var = num[0] + var * 0x10 - '0';              \
    else if (A95_ISHEXUP(num[0])) var = num[0] + var * 0x10 - ('A' - 10);
#define A95_NUMBER()                                                       \
    while (A95_ISDIGIT(*sp8)) num[k++] = *sp8++;                           \
    num[k] = 0;

// NONMATCHING: 98.1% register allocation of the hoisted buffer pointers; logic verified block by block.
// The target addresses tok/def/undef/tgt/rec as separate pooled objects (`addi r18,r17,0` for the token buffer, so the
// constant 5 is not hoisted and the size is 3988); with five separate static arrays instead of lbl_804AAED8 the size
// matches but the register numbering does not (and lbl_804AAED8 is also used by main_800068C0.cpp).
extern "C" void fn_8006A95C(char* arg0) {
    char* sp8 = arg0;
    char num[0x400];
    int k;
    int n;
    char* rec = lbl_804AAED8.rec;
    char* inp = lbl_80449C10;
    char* outd = lbl_8044A010;
    char* tgt = lbl_804AAED8.tgt;
    char* undef = lbl_804AAED8.undef;
    char* def = lbl_804AAED8.def;
    char* tok = lbl_804AAED8.tok;
    lbl_8054DD28 = arg0;
    while (*sp8 != 0) {
        while (*sp8 == '\n' || *sp8 == '\r' || *sp8 == ' ' || *sp8 == '\t') sp8++;
        if (*sp8 == 0) break;
        if (*sp8 != '/') {
            n = 0;
            if (*sp8 == '"') {
                sp8++;
                while (*sp8 != 0 && *sp8 != '"') tok[n++] = *sp8++;
                if (*sp8 == '"') sp8++;
            } else {
                while (*sp8 != 0 && *sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t')
                    tok[n++] = *sp8++;
            }
            tok[n] = 0;
            continue;
        }
        sp8++;
        if (STD_strncmp(sp8, "memento", fn_8003C0FC("memento")) != 0 && fn_8006B8F0(&sp8, "mem")) {
            k = 0;
            A95_NUMBER();
            lbl_8054D110 = STD_atoi(num);
        } else if (fn_8006B8F0(&sp8, "cfg-define")) {
            n = fn_8003C0FC(lbl_804AAED8.def);
            while (*sp8 != 0 && *sp8 != ' ') def[n++] = *sp8++;
            def[n++] = ';';
            def[n] = 0;
        } else if (fn_8006B8F0(&sp8, "cfg-undef")) {
            n = fn_8003C0FC(lbl_804AAED8.undef);
            while (*sp8 != 0 && *sp8 != ' ') undef[n++] = *sp8++;
            undef[n++] = ';';
            undef[n] = 0;
        } else if (fn_8006B8F0(&sp8, "cfg-target")) {
            n = fn_8003C0FC(lbl_804AAED8.tgt);
            if (n > 0) tgt[n++] = '+';
            while (*sp8 != 0 && *sp8 != ' ') tgt[n++] = *sp8++;
            tgt[n] = 0;
        } else if (fn_8006B8F0(&sp8, "fps")) {
            lbl_8054DD58 = 1;
        } else if (fn_8006B8F0(&sp8, "nodirectXhardware")) {
            lbl_8054DD5C = 1;
        } else if (fn_8006B8F0(&sp8, "fullscreen")) {
            lbl_8054DD2C = 1;
        } else if (fn_8006B8F0(&sp8, "NoNetThreads")) {
            lbl_8054DD30 = 1;
        } else if (fn_8006B8F0(&sp8, "res")) {
            if (A95_ISDIGIT(*sp8)) {
                k = 0;
                A95_NUMBER();
                lbl_8054D114 = STD_atoi(num);
            }
            if ((*sp8 == 'x' || *sp8 == '*') && A95_ISDIGIT(sp8[1])) {
                k = 0;
                sp8++;
                A95_NUMBER();
                lbl_8054D118 = STD_atoi(num);
            }
            if (*sp8 == '@' && A95_ISDIGIT(sp8[1])) {
                sp8++;
                k = 0;
                A95_NUMBER();
                lbl_8054D11C = STD_atoi(num);
            }
        } else if (fn_8006B8F0(&sp8, "vsync")) {
            lbl_8054DD34 = 1;
            if (*sp8 == ':' && A95_ISDIGIT(sp8[1])) {
                sp8++;
                k = 0;
                A95_NUMBER();
                lbl_8054DD34 = STD_atoi(num);
            }
        } else if (STD_strncmp(sp8, "wog", fn_8003C0FC("wog")) == 0 || STD_strncmp(sp8, "wol", fn_8003C0FC("wol")) == 0) {
            if (STD_strncmp(sp8, "wog", fn_8003C0FC("wog")) == 0) lbl_8054DD3C = 1;
            lbl_8054DD38 = 0;
            sp8 += 3;
            while (*sp8 != 0 && *sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t') {
                A95_HEX(lbl_8054DD38)
            }
        } else {
            if (fn_8006B8F0(&sp8, "loadmask")) {
                if (sp8[0] == ':' && sp8[1] == '0') lbl_8054D120 = 0;
                while (*sp8 != 0 && *sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t') sp8++;
            }
            if (fn_8006B8F0(&sp8, "binload")) {
                if (STD_strncmpi(sp8, "/no", 3) == 0) lbl_8054D12C = 0;
                else if (STD_strncmpi(sp8, "/ed", 3) == 0) lbl_8054D12C = 1;
                else if (STD_strncmpi(sp8, "/de", 3) == 0) lbl_8054D12C = 2;
                else if (STD_strncmpi(sp8, "/fe", 3) == 0) lbl_8054D12C = 3;
                sp8 += 3;
            } else if (fn_8006B8F0(&sp8, "tracebin")) {
                lbl_8054DD48 = 0;
                while (*sp8 != 0 && *sp8 != '/' && *sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t') {
                    A95_HEX(lbl_8054DD48)
                }
                if (STD_strncmpi(sp8, "/map", 4) == 0) lbl_8054DD4C = 1;
                else if (STD_strncmpi(sp8, "/tex", 4) == 0) lbl_8054DD4C = 2;
                else if (STD_strncmpi(sp8, "/snd", 4) == 0) lbl_8054DD4C = 3;
                else if (STD_strncmpi(sp8, "/txt", 4) == 0) lbl_8054DD4C = 4;
                else if (STD_strncmpi(sp8, "/mgm", 4) == 0) lbl_8054DD4C = 5;
                else if (STD_strncmpi(sp8, "/feu", 4) == 0) lbl_8054DD4C = 7;
                sp8 += 4;
                if (*sp8 == '/') {
                    sp8++;
                    lbl_8054DD40 = 0;
                    while (*sp8 != '\t' && *sp8 != '\n' && *sp8 != 0 && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '-') {
                        A95_HEX(lbl_8054DD40)
                    }
                    if (*sp8 == '-') {
                        sp8++;
                        lbl_8054DD44 = 0;
                        while (*sp8 != 0 && *sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t' && *sp8 != '-') {
                            A95_HEX(lbl_8054DD44)
                        }
                    }
                }
            } else if (fn_8006B8F0(&sp8, "binbuffersize")) {
                k = 0;
                A95_NUMBER();
                lbl_8054D0E8 = STD_atoi(num) << 10;
            } else if (fn_8006B8F0(&sp8, "lang")) {
                if (*sp8 == '/') {
                    sp8++;
                    lbl_8054DD7C[0] = *sp8++;
                    lbl_8054DD7C[1] = *sp8++;
                }
            } else if (fn_8006B8F0(&sp8, "nocpp")) {
                lbl_8054D128 = 0;
            } else if (fn_8006B8F0(&sp8, "nocrashreporter")) {
                lbl_8054DD54 = 1;
            } else if (fn_8006B8F0(&sp8, "openshare")) {
                lbl_8054DC18 = 1;
            } else if (fn_8006B8F0(&sp8, "readonly")) {
                lbl_8054DC1C = 1;
                lbl_8054DC18 = 1;
            } else if (fn_8006B8F0(&sp8, "gobsip")) {
                lbl_8054DD74 = 1;
            } else if (fn_8006B8F0(&sp8, "gobs")) {
                lbl_8054DD70 = 1;
            } else if (fn_8006B8F0(&sp8, "offlineTool")) {
                lbl_8054DD78 = 1;
            } else if (fn_8006B8F0(&sp8, "loadrecord")) {
                lbl_8054DD64 = 1;
                k = 0;
                sp8++;
                while (*sp8 != ' ' && *sp8 != 0) rec[k++] = *sp8++;
                rec[k] = 0;
            } else if (fn_8006B8F0(&sp8, "saverecord")) {
                lbl_8054DD60 = 1;
            } else if (fn_8006B8F0(&sp8, "lobbatch")) {
                lbl_8054DD68 = 1;
            } else if (fn_8006B8F0(&sp8, "scriptretail")) {
                lbl_8054DD6C = 1;
            } else if (!fn_8006B8F0(&sp8, "savebackup")) {
                if (fn_8006B8F0(&sp8, "inputfile")) {
                    lbl_8054DB68 = 1;
                    n = 0;
                    while (*sp8 == '\n' || *sp8 == '\r' || *sp8 == ' ' || *sp8 == '\t') sp8++;
                    if (*sp8 == '"') {
                        sp8++;
                        while (*sp8 != '"' && *sp8 != 0) inp[n++] = *sp8++;
                        if (*sp8 == 0) fn_800068C0("not matching the second quote for the inputfile command");
                        sp8++;
                    } else {
                        while (*sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t' && *sp8 != 0)
                            inp[n++] = *sp8++;
                    }
                    inp[n] = 0;
                    fn_8003C134(lbl_804A0F70, inp);
                } else if (fn_8006B8F0(&sp8, "outputdir")) {
                    n = 0;
                    while (*sp8 == '\n' || *sp8 == '\r' || *sp8 == ' ' || *sp8 == '\t') sp8++;
                    if (*sp8 == '"') {
                        sp8++;
                        while (*sp8 != '"' && *sp8 != 0) outd[n++] = *sp8++;
                        if (*sp8 == 0) fn_800068C0("not matching the second quote for the outputDir command");
                        sp8++;
                    } else {
                        while (*sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t' && *sp8 != 0)
                            outd[n++] = *sp8++;
                    }
                    outd[n] = 0;
                } else {
                    while (*sp8 != 0 && *sp8 != '\n' && *sp8 != '\r' && *sp8 != ' ' && *sp8 != '\t') sp8++;
                }
            }
        }
    }
}
