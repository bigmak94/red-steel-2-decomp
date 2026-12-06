// ViD engine core (LyN): filter tables, modifier/object apply helpers, OBJ tick-apply flags. Packet D0169,
// main.dol 8006A8B8-8006D3F0 (part of a larger TU).
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

class OBJ;
class MDF;
class TOOarray;
class ViD;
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

struct COB_Anim_ { char p0[0xc]; unsigned long a, b, c, d, e, f; };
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
    void RLS_Alloc(unsigned char a, unsigned long b);
    void Request_SwitchBufferMode(unsigned long a, unsigned long b);
};

class SLib { public: void ReadConfig(); };

class COB {
public:
    static void NavNodeBufferApply();
};

class ViD {
public:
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
extern char lbl_804AAED8[0x600];          // config scratch buffers (+0x100 / +0x300 / +0x500)
extern unsigned long lbl_8054D170;
extern unsigned long lbl_8054D160;
extern unsigned long lbl_8054DDF8;
extern float lbl_8054E110;
extern short lbl_8054D1E0;
void IO_Update();
extern "C" void fn_80024DF4();
extern "C" void fn_800FEC14();
extern "C" void fn_801B7008(void* p, unsigned long n);
extern "C" void fn_801A7D8C();
extern "C" void fn_801A7D28();
extern "C" void fn_801B0F9C();
extern "C" void fn_801B1080();
void SCR_ComUpdate();
extern "C" void* fn_8038FAE0();
extern "C" void fn_800798D4(void* o, unsigned long a, unsigned long b);
extern "C" void fn_8006E08C(void* o, unsigned long n);
extern "C" void fn_802821EC(void* p);
extern "C" void fn_80024EBC();
extern "C" void fn_8003E6DC();
extern "C" void fn_80067790();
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
// NONMATCHING: 92.0% register layout of the free path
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
// NONMATCHING: 96.6% pointer arithmetic order in the append
void ViD::AddFilter(unsigned long type, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    unsigned short t = (unsigned short)type;
    if (t >= 5) return;
    unsigned long* cnt = (unsigned long*)((char*)this + 0x7788 + t * 4);
    unsigned long* e = (unsigned long*)((char*)this + t * 0x140 + (*cnt) * 0x14 + 0x7148);
    e[0] = type;
    e[1] = a;
    e[2] = b;
    e[3] = c;
    e[4] = d;
    (*cnt)++;
}

// ---- 8006C02C: clear the five filter counts and the filter flag ----
extern "C" void fn_8006C02C(char* self) {
    for (int i = 0; i < 5; i++) *(unsigned long*)(self + 0x7788 + i * 4) = 0;
    lbl_8054DE98 = 0;
}

// ---- 8006C058 ViD::b_TestFilterModifier: every modifier filter entry must accept the arg ----
// NONMATCHING: 92.1% switch fallthrough block order
long ViD::b_TestFilterModifier(void* arg) {
    unsigned long count = OF(this, 0x778c);
    if (count == 0) return 1;
    char* a = (char*)arg;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long* e = (unsigned long*)((char*)this + 0x7288 + i * 0x14);
        switch (e[0]) {
        case 0x50001:
            if (e[1] != *(unsigned short*)(a + 0xa)) return 0;
            if (((long (*)(void*, unsigned long, unsigned long, unsigned long))
                    (*(void**)((char*)*(void**)a + 0x28)))(a, e[2], e[3], e[4]))
                break;
            return 0;
        case 0x40001:
            if (e[4] == *(unsigned short*)(a + 0xa)) break;
            /* fall through */
        case 0x30001:
            if (e[3] == *(unsigned short*)(a + 0xa)) break;
            /* fall through */
        case 0x20001:
            if (e[2] == *(unsigned short*)(a + 0xa)) break;
            /* fall through */
        case 0x10001:
            if (e[1] == *(unsigned short*)(a + 0xa)) break;
            /* fall through */
        case 0x90001:
            if (*(unsigned short*)(a + 0xc) == e[1]) break;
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
// NONMATCHING: 91.0% branch layout of the 0x10003 test
extern "C" long fn_8006C518(char* self, char* arg) {
    unsigned long count = OF(self, 0x7794);
    if (count == 0) return 1;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long* e = (unsigned long*)(self + 0x7508 + i * 0x14);
        if (e[0] == 0x10003) {
            unsigned long fl = OF(arg, 0x10);
            if (e[1] != 0xFFFFFFFF && (fl & e[1]) == 0) return 0;
            if (fl & e[2]) return 0;
        }
    }
    return 1;
}

// ---- 8006C5A4 ViD::b_TestFilterMaterial: material filter test against the arg's u16 at +0 ----
// NONMATCHING: 92.8% branch layout of the material test
long ViD::b_TestFilterMaterial(void* arg) {
    unsigned long count = OF(this, 0x7790);
    if (count == 0) return 1;
    for (unsigned long i = 0; i < count; i++) {
        unsigned long* e = (unsigned long*)((char*)this + 0x73c8 + i * 0x14);
        if (e[0] == 0x10002) {
            unsigned short a0 = *(unsigned short*)arg;
            if ((a0 & e[1]) == 0) return 0;
            if (a0 & e[2]) return 0;
        }
    }
    return 1;
}

// ---- 8006C618 CobFrame: step the two COB animation values toward their targets ----
// NONMATCHING: 93.8% sub-block layout
void CobFrame() {
    {
        COB_Anim_* s = &lbl_804B2AC8;
        unsigned long diff = s->b - s->a;
        if (diff < s->c) s->a = s->a + diff;
        else s->a = s->a + s->c;
    }
    {
        COB_Anim_* s = &lbl_804B2AC8;
        unsigned long diff = s->e - s->d;
        if (diff < s->f) s->d = s->d + diff;
        else s->d = s->d + s->f;
    }
    lbl_8054DEF8 = 0;
    COB::NavNodeBufferApply();
}

// ---- 8006C68C ViD::b_OBJCanApply: may this object take part in the apply pass (sets the sector/apply bits) ----
// NONMATCHING: 92.7% register allocation in the sector loop and flag update
long ViD::b_OBJCanApply(OBJ* o, unsigned char*) {
    char* ob = (char*)o;
    unsigned long f18 = OF(ob, 0x18);
    unsigned long f14 = OF(ob, 0x14);
    long r5 = 1;
    if (f18 & 0x300100) return 0;
    if (f18 & 0x04000000) return 0;
    if (OF(this, 0x8a04) == 0 && !(f14 & 0x40000)) {
        unsigned long f1c = OF(ob, 0x1c);
        if ((f1c & 0x0FFFFFFF) == OF(this, 0x8a10) && (f1c & 0x10000000)) {
            r5 = f1c & 0x20000000;
        } else {
            char* uni = (char*)lbl_8054DD84;
            r5 = 1;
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
            unsigned long v = (OF(ob, 0x1c) | 0x10000000) & 0xF0000000;
            OF(ob, 0x1c) = v;
            v |= OF(this, 0x8a10);
            OF(ob, 0x1c) = v;
            if (r5 == 0) {
                v &= ~0x20000000ul;
                OF(ob, 0x1c) = v;
            } else {
                v |= 0x20000000;
                OF(ob, 0x1c) = v;
            }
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
// NONMATCHING: 73.4% float register assignment and loop-test layout
void ViD::ApplyOnePass(TOOarray& arr) {
    char* ar = (char*)&arr;
    unsigned long n = OF(ar, 0xc);
    char* self = (char*)this;
    if (n == 0) return;
    float f28 = *(float*)((char*)lbl_8054DD84 + 0x41c4);
    if (!(f28 >= 0.0001f)) f28 = lbl_8054DBB8;
    float f31 = 0.0000001f;
    float f29 = 0.0f;
    float f30 = f29;
    float f27 = lbl_8054DBB8;
    unsigned long k = 0;
    float f0 = f27 + *(float*)(self + 0x41c8);
    while (f29 + f28 - f31 < f0) {
        for (unsigned long i = 0; i < n; i++) {
            MDF* elem = *(MDF**)(*(char**)ar + i * OF(ar, 4));
            lbl_8054DBB8 = f28;
            elem->CallCallback(0x1FFFF, 0);
            elem->Apply();
            if (OF(elem, 4) & 2) elem->CallCallback(0x2FFFF, 0);
            lbl_8054DBB8 = f27;
        }
        k++;
        f29 = f29 + f28;
        if (k >= OF(lbl_8054DD84, 0x41cc)) goto apply_done;
        if (f30 == f27) goto apply_done;
        f0 = f27 + *(float*)(self + 0x41c8);
    }
    *(float*)(self + 0x41c8) = f0 - f29;
    fn_80025170(ar);
    return;
apply_done:
    fn_80025170(ar);
    *(float*)(self + 0x41c8) = 0.0f;
}

// ---- 8006CA18: empty virtual apply (MDF::Apply in the base) ----
extern "C" void fn_8006CA18() {}

// ---- 8006CA1C ViD::Apply: apply the WOR list, then every apply pass (tick-flag toggled at the end) ----
// NONMATCHING: 93.0% loop and branch layout in the apply passes
extern "C" void fn_8006CA1C(void* vself) {
    char* self = (char*)vself;
    if (OF(self, 4) & 1) SCR_ApplyUniverse();
    for (unsigned long i = 0; i < OF(self, 0x10); i++) {
        void* w = *(void**)(self + 0x18 + i * 4);
        if (w) ((WOR*)w)->Apply();
    }
    for (unsigned long k = 0, off = 0; k < 0x40; k++, off += 0x14) {
        char* e = self + off;
        unsigned long n = OF(e, 0x41f0);
        unsigned long i = 0;
        while (i < n) {
            char* data = *(char**)(e + 0x41e4);
            OBJ* obj = *(OBJ**)(data + i * OF(e, 0x41e8));
            if (obj->b_SameTickApply()) {
                i++;
                continue;
            }
            long a = 0, b = 0;
            for (;;) {
                char* q = *(char**)((char*)obj + 0x8c);
                if (!q) break;
                char* nx = *(char**)(q + 0x18);
                if (!nx) break;
                if (((OBJ*)nx)->b_SameTickApply()) break;
                obj = (OBJ*)nx;
                a = 1;
            }
            for (;;) {
                char* q = *(char**)((char*)obj + 0x8);
                if (!q) break;
                char* nx = *(char**)(q + 0x4);
                if (!nx) break;
                if (((OBJ*)nx)->b_SameTickApply()) break;
                if (*(char**)(nx + 0x8c) != *(char**)((char*)obj + 0x8c)) break;
                obj = (OBJ*)nx;
                b = 1;
            }
            obj->SetTickApply();
            if (((ViD*)self)->b_OBJCanApply(obj, 0)) {
                unsigned char before = *((unsigned char*)obj + 0x28);
                obj->Apply();
                if (!b && !a && *((unsigned char*)obj + 0x28) != before) i--;
            }
            if (b || a) i--;
            i++;
        }
    }
    OF(self, 0x7140) = (OF(self, 0x7140) == 0);
}

// ---- 8006CBCC OBJ::b_SameTickApply: 1 when the object's tick flags already match the ViD tick state ----
// NONMATCHING: 84.3% flag/branch layout of the early returns
long OBJ::b_SameTickApply() {
    unsigned long f6 = OF(this, 0x18);
    if (f6 & 0x40000) return 0;
    unsigned long u7140 = OF(lbl_8054DD84, 0x7140);
    long r = 1;
    unsigned long a = 0;
    if (u7140 != 0 && (f6 & 0x01000000)) a = 1;
    if (a) return r;
    unsigned long t = 0;
    if (u7140 != 0) t = 1;
    else if (f6 & 0x01000000) t = 1;
    if (t != 0) r = 0;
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
// NONMATCHING: 97.8% register allocation
extern "C" void fn_8006CC74(char* self) {
    unsigned long off = 0;
    for (unsigned long k = 0; k < 0x40; k++, off += 0x14) {
        char* e = self + off;
        unsigned long n = OF(e, 0x41f0);
        for (unsigned long i = 0; i < n; i++) {
            char* data = *(char**)(e + 0x41e4);
            OBJ* obj = *(OBJ**)(data + i * OF(e, 0x41e8));
            if (OF(obj, 0x14) & 0x8) {
                obj->UpdateSectoApply(0);
                obj->UpdateSectoApply(1);
            }
        }
    }
}

// ---- 8006CD08: per-frame ViD update (callbacks, apply passes, render params, deferred object refresh) ----
// NONMATCHING: 96.9% register allocation (e, old-flag and loop temporaries)
extern "C" void fn_8006CD08(void* vself) {
    char* self = (char*)vself;
    unsigned long flag = 0;
    fn_8003D8B0();
    IO_Update();
    unsigned long old779c = OF(self, 0x779c);
    OF(self, 0x77a0) = 1;
    if (old779c) {
        fn_8006D3F0(self);
        OF(self, 0x779c) = 0;
        flag = 1;
    }
    fn_80024DF4();
    lbl_8054DD88 = lbl_8054DD8C;
    SnP_Manager::po_GetManager()->OneFrame();
    CobFrame();
    fn_800FEC14();
    {
        void* k = lbl_8054E178;
        (*(void(**)(void*))((char*)*(void**)k + 0x58))(k);
    }
    fn_801B7008(lbl_8054E004, 1);
    fn_801A7D8C();
    fn_801A7D28();
    fn_801B0F9C();
    fn_801B1080();
    SCR_ComUpdate();
    if (OF(self, 0x9cb4)) {
        ((ViD*)self)->CallCallbackOnObjects(0x1BFFFF);
        OF(self, 0x9cb4) = 0;
        flag = 1;
    }
    if (OF(self, 0x9cb8)) {
        ((ViD*)self)->CallCallbackOnObjects(0x1CFFFF);
        OF(self, 0x9cb8) = 0;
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
    SUB* sub = *(SUB**)(self + 0x9cc0);
    sub->Tick(lbl_8054DBB8);
    {
        void* p = fn_8038FAE0();
        (*(void(**)(void*, float))((char*)*(void**)p + 0xc))(p, lbl_8054DBBC * lbl_8054D0D8);
    }
    lbl_8054DD88 = 0;
    ((ViD*)self)->UpdateRayCastOptim();
    {
        void* k = lbl_8054E004;
        (*(void(**)(void*, unsigned long))((char*)*(void**)k + 0x40))(k, 1);
    }
    void* b00 = lbl_8054EB00;
    void* b08 = lbl_8054EB08;
    if (!(b00 && OF(b00, 4)) && !(b08 && OF(b08, 4))) {
        if (flag == 0) {
            fn_800798D4(self, 0, 1);
        } else {
            void* p = ((ViD*)self)->pt_GetActiverRenderParams(1);
            void* k = lbl_8054E178;
            (*(void(**)(void*, unsigned long, void*))((char*)*(void**)k + 0x24))(k, 0x10, (void*)OF(p, 4));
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
                void* mtx = fn_8006D108(e, 1, 1);
                flag = (unsigned long)mtx;
                void* old = ((OBJ*)e)->pt_GetMatrixOld();
                if (old != mtx) memcpy(old, mtx, 0x90);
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
        void* k = lbl_8054E004;
        unsigned long st = (*(unsigned long(**)(void*))((char*)*(void**)k + 0x34))(k);
        if (st <= 0x19 && fn_80270184() == 0) {
            fn_8003E6DC();
            fn_80067790();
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
    OF(self, 0x9c18) = 0;
}

// ---- 8006D108: return the object's first word; first refreshes its matrix when flagged (bit 27) and asked ----
extern "C" void* fn_8006D108(void* o, unsigned long x, unsigned long flag) {
    if (flag != 0 && (OF(o, 0x18) & 0x08000000)) fn_801109FC(o, x, 1);
    return *(void**)o;
}

// ---- 8006D154: rebuild the ViD object lists (queue, release, re-tick) and toggle the two state flags ----
struct ViD_List_ { char* data; unsigned long stride; char p8[4]; unsigned long count; };

// NONMATCHING: 97.8% stack/register layout of the loop temporaries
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
        e = *(char**)(*(char**)((char*)lbl_8054DD84 + 0x4138) + i * OF(lbl_8054DD84, 0x413c));
        if (e && (OF(e, 0x18) & 0x10)) {
            ((OBJ*)e)->SetTickApply();
            fn_8006D3BC(e);
            ((OBJ*)e)->Reinit();
        }
    }
    for (unsigned long i = 0; i < OF(lbl_8054DD84, 0x4144); i++) {
        e = *(char**)(*(char**)((char*)lbl_8054DD84 + 0x4138) + i * OF(lbl_8054DD84, 0x413c));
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
// NONMATCHING: 94.4% stack layout of the locals and register allocation
#define CFGKEY(off) ((const char*)(K + (off)))
extern "C" void fn_8006B9EC() {
    char* K = (char*)lbl_804261F8;
    char* B = (char*)lbl_804AAED8;
    char buf[8];
    unsigned long found, found2;
    fn_8003C134(buf, lbl_8044CCE0[lbl_8054D170]);
    for (unsigned long i = 0; i < fn_8003C0FC(buf); i++) buf[i] = STD_toupper(buf[i]);
    CFG_Define(buf);
    {
        char* seg = B + 0x100;
        if (seg && *seg) {
            for (char* p = B + 0x100; *p; p++) {
                if (*p == ';') {
                    *p = 0;
                    CFG_Define(seg);
                    seg = p + 1;
                }
            }
        }
    }
    {
        char* seg = B + 0x300;
        if (seg && *seg) {
            for (char* p = B + 0x300; *p; p++) {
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
    if (!found) fv = 0.0f;
    *(float*)(((char*)lbl_8054DD84) + 0x41c4) = fv;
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
    unsigned long found2ec = found;
    unsigned long v304 = fn_8002F8E4(CFGKEY(0x304), &found2);
    unsigned long r5 = (found2 == 0) || (v304 != 0);
    if (found2ec && v2ec != 0) ((K3D_S*)lbl_8054E178)->RLS_Alloc((unsigned char)v2ec, r5);
    else ((K3D_S*)lbl_8054E178)->RLS_Alloc(1, r5);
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
            void* p = fn_8038FAE0();
            (*(void(**)(void*, char*))((char*)*(void**)p + 0xd4))(p, sv);
        }
    }
    {
        char* sv = CFG_GetVariable(CFGKEY(0x380));
        if (sv && *sv) {
            void* p = fn_8038FAE0();
            (*(void(**)(void*, char*))((char*)*(void**)p + 0xd0))(p, sv);
        }
    }
    v = fn_8002F8E4(CFGKEY(0x398), &found);
    if (found) lbl_8054D1E0 = (short)(unsigned short)v;
    v = fn_8002F8E4(CFGKEY(0x3ac), &found);
    if (found) fn_8009F658(v);
    else fn_8009F658(1);
}

// ---- 8006A95C: command-line option tokenizer ("/mem", "/res", "/vsync", "/binload", "/inputfile"...) ----
extern "C" int STD_strncmp(const char* a, const char* b, int n);
extern "C" int STD_atoi(const char* s);
extern "C" void fn_800068C0(const char* s);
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

// NONMATCHING: 73.6% sp8 kept in a register instead of the stack slot, block layout differs (logic checked against the asm)
extern "C" void fn_8006A95C(char* arg0) {
    char num[0x20];
    char* sp8 = arg0;
    lbl_8054DD28 = arg0;
    char* defbuf = lbl_804AAED8 + 0x100;
    char* undefbuf = lbl_804AAED8 + 0x300;
    char* tgtbuf = lbl_804AAED8 + 0x500;
    char* recbuf = lbl_804AAED8 + 0x700;
    while (*sp8 != 0) {
        char* p = sp8;
        while (*p == 0x20 || *p == 0x0a || *p == 0x0d || *p == 9) p++;
        sp8 = p;
        if (*p == 0) break;
        if (*p != '/') {
            int n = 0;
            if (*p == '"') {
                char* q = p + 1;
                sp8 = q;
                for (;;) {
                    char t = *q;
                    if (t == 0) break;
                    if (t == '"') { sp8 = q + 1; break; }
                    lbl_804AAED8[n++] = t;
                    q++;
                    sp8 = q;
                }
            } else {
                char* q = sp8;
                for (;;) {
                    char t = *q;
                    if (!(t != 0 && t != 0x0a && t != 0x0d && t != 0x20 && t != 9)) break;
                    lbl_804AAED8[n++] = t;
                    q++;
                    sp8 = q;
                }
            }
            lbl_804AAED8[n] = 0;
            continue;
        }
        sp8 = p + 1;
        if (STD_strncmp(sp8, "memento", 7) != 0 && fn_8006B8F0(&sp8, "mem") != 0) {
            char* d = sp8;
            int k = 0;
            while (A95_ISDIGIT(*d)) { num[k++] = *d++; sp8 = d; }
            num[k] = 0;
            lbl_8054D110 = STD_atoi(num);
        } else if (fn_8006B8F0(&sp8, "cfg-define") != 0) {
            int n = (int)fn_8003C0FC(defbuf);
            while (*sp8 != 0 && *sp8 != 0x20) { defbuf[n++] = *sp8; sp8++; }
            defbuf[n] = ';';
            defbuf[n + 1] = 0;
        } else if (fn_8006B8F0(&sp8, "cfg-undef") != 0) {
            int n = (int)fn_8003C0FC(undefbuf);
            while (*sp8 != 0 && *sp8 != 0x20) { undefbuf[n++] = *sp8; sp8++; }
            undefbuf[n] = ';';
            undefbuf[n + 1] = 0;
        } else if (fn_8006B8F0(&sp8, "cfg-target") != 0) {
            int n = (int)fn_8003C0FC(tgtbuf);
            if (n > 0) tgtbuf[n++] = '+';
            while (*sp8 != 0 && *sp8 != 0x20) { tgtbuf[n++] = *sp8; sp8++; }
            tgtbuf[n] = 0;
        } else if (fn_8006B8F0(&sp8, "fps") != 0) {
            lbl_8054DD58 = 1;
        } else if (fn_8006B8F0(&sp8, "nodirectXhardware") != 0) {
            lbl_8054DD5C = 1;
        } else if (fn_8006B8F0(&sp8, "fullscreen") != 0) {
            lbl_8054DD2C = 1;
        } else if (fn_8006B8F0(&sp8, "NoNetThreads") != 0) {
            lbl_8054DD30 = 1;
        } else if (fn_8006B8F0(&sp8, "res") != 0) {
            char* d = sp8;
            int k = 0;
            if (A95_ISDIGIT(sp8[0])) {
                while (A95_ISDIGIT(*d)) { num[k++] = *d++; sp8 = d; }
                num[k] = 0;
                lbl_8054D114 = STD_atoi(num);
            }
            if ((sp8[0] == 'x' || sp8[0] == '*') && A95_ISDIGIT(sp8[1])) {
                sp8++;
                d = sp8;
                k = 0;
                while (A95_ISDIGIT(*d)) { num[k++] = *d++; sp8 = d; }
                num[k] = 0;
                lbl_8054D118 = STD_atoi(num);
            }
            if (sp8[0] == '@' && A95_ISDIGIT(sp8[1])) {
                sp8++;
                d = sp8;
                k = 0;
                while (A95_ISDIGIT(*d)) { num[k++] = *d++; sp8 = d; }
                num[k] = 0;
                lbl_8054D11C = STD_atoi(num);
            }
        } else if (fn_8006B8F0(&sp8, "vsync") != 0) {
            lbl_8054DD34 = 1;
            if (sp8[0] == ':' && A95_ISDIGIT(sp8[1])) {
                sp8++;
                char* d = sp8;
                int k = 0;
                while (A95_ISDIGIT(*d)) { num[k++] = *d++; sp8 = d; }
                num[k] = 0;
                lbl_8054DD34 = STD_atoi(num);
            }
        } else if (STD_strncmp(sp8, "wog", 3) == 0 || STD_strncmp(sp8, "wol", 3) == 0) {
            if (STD_strncmp(sp8, "wog", 3) == 0) lbl_8054DD3C = 1;
            lbl_8054DD38 = 0;
            sp8 += 3;
            for (;;) {
                char c = *sp8;
                if (c == 0 || c == 0x0a || c == 0x0d || c == 0x20 || c == 9) break;
                char u = (char)STD_toupper((char)*sp8);
                sp8++;
                if (A95_ISDIGIT(u)) lbl_8054DD38 = (u + lbl_8054DD38 * 0x10) - 0x30;
                else if (A95_ISHEXUP(u)) lbl_8054DD38 = (u + lbl_8054DD38 * 0x10) - 0x37;
            }
        } else {
            if (fn_8006B8F0(&sp8, "loadmask") != 0) {
                if (sp8[0] == ':' && sp8[1] == '0') lbl_8054D120 = 0;
                while (*sp8 != 0 && *sp8 != 0x0a && *sp8 != 0x0d && *sp8 != 0x20 && *sp8 != 9) sp8++;
            }
            if (fn_8006B8F0(&sp8, "binload") != 0) {
                if (STD_strncmpi(sp8, "/no", 3) == 0) lbl_8054D12C = 0;
                else if (STD_strncmpi(sp8, "/ed", 3) == 0) lbl_8054D12C = 1;
                else if (STD_strncmpi(sp8, "/de", 3) == 0) lbl_8054D12C = 2;
                else if (STD_strncmpi(sp8, "/fe", 3) == 0) lbl_8054D12C = 3;
                sp8 += 3;
            } else if (fn_8006B8F0(&sp8, "tracebin") != 0) {
                lbl_8054DD48 = 0;
                for (;;) {
                    char c = *sp8;
                    if (c == 0 || c == '/' || c == 0x0a || c == 0x0d || c == 0x20 || c == 9) break;
                    char u = (char)STD_toupper(c);
                    sp8++;
                    if (A95_ISDIGIT(u)) lbl_8054DD48 = (u + lbl_8054DD48 * 0x10) - 0x30;
                    else if (A95_ISHEXUP(u)) lbl_8054DD48 = (u + lbl_8054DD48 * 0x10) - 0x37;
                }
                if (STD_strncmpi(sp8, "/map", 4) == 0) lbl_8054DD4C = 1;
                else if (STD_strncmpi(sp8, "/tex", 4) == 0) lbl_8054DD4C = 2;
                else if (STD_strncmpi(sp8, "/snd", 4) == 0) lbl_8054DD4C = 3;
                else if (STD_strncmpi(sp8, "/txt", 4) == 0) lbl_8054DD4C = 4;
                else if (STD_strncmpi(sp8, "/mgm", 4) == 0) lbl_8054DD4C = 5;
                else if (STD_strncmpi(sp8, "/feu", 4) == 0) lbl_8054DD4C = 7;
                sp8 += 4;
                if (sp8[0] == '/') {
                    sp8 += 1;
                    lbl_8054DD40 = 0;
                    for (;;) {
                        char c = *sp8;
                        if (!((unsigned char)(c - 9) > 1 && c != 0 && c != 0x0d && c != 0x20)) break;
                        if (c == '-') {
                            sp8 += 1;
                            lbl_8054DD44 = 0;
                            for (;;) {
                                char c2 = *sp8;
                                if (c2 == 0 || c2 == 0x0a || c2 == 0x0d || c2 == 0x20 || c2 == 9 || c2 == '-') break;
                                char u = (char)STD_toupper(c2);
                                sp8++;
                                if (A95_ISDIGIT(u)) lbl_8054DD44 = (u + lbl_8054DD44 * 0x10) - 0x30;
                                else if (A95_ISHEXUP(u)) lbl_8054DD44 = (u + lbl_8054DD44 * 0x10) - 0x37;
                            }
                            break;
                        }
                        char u = (char)STD_toupper(c);
                        sp8++;
                        if (A95_ISDIGIT(u)) lbl_8054DD40 = (u + lbl_8054DD40 * 0x10) - 0x30;
                        else if (A95_ISHEXUP(u)) lbl_8054DD40 = (u + lbl_8054DD40 * 0x10) - 0x37;
                    }
                }
            } else if (fn_8006B8F0(&sp8, "binbuffersize") != 0) {
                char* d = sp8;
                int k = 0;
                while (A95_ISDIGIT(*d)) { num[k++] = *d++; sp8 = d; }
                num[k] = 0;
                lbl_8054D0E8 = STD_atoi(num) << 10;
            } else if (fn_8006B8F0(&sp8, "lang") != 0) {
                if (sp8[0] == '/') {
                    lbl_8054DD7C[0] = sp8[1];
                    lbl_8054DD7C[1] = sp8[2];
                    sp8 += 3;
                }
            } else if (fn_8006B8F0(&sp8, "nocpp") != 0) {
                lbl_8054D128 = 0;
            } else if (fn_8006B8F0(&sp8, "nocrashreporter") != 0) {
                lbl_8054DD54 = 1;
            } else if (fn_8006B8F0(&sp8, "openshare") != 0) {
                lbl_8054DC18 = 1;
            } else if (fn_8006B8F0(&sp8, "readonly") != 0) {
                lbl_8054DC1C = 1;
                lbl_8054DC18 = 1;
            } else if (fn_8006B8F0(&sp8, "gobsip") != 0) {
                lbl_8054DD74 = 1;
            } else if (fn_8006B8F0(&sp8, "gobs") != 0) {
                lbl_8054DD70 = 1;
            } else if (fn_8006B8F0(&sp8, "offlineTool") != 0) {
                lbl_8054DD78 = 1;
            } else if (fn_8006B8F0(&sp8, "loadrecord") != 0) {
                lbl_8054DD64 = 1;
                int n = 0;
                sp8 += 1;
                while (*sp8 != 0x20 && *sp8 != 0) { recbuf[n++] = *sp8; sp8++; }
                recbuf[n] = 0;
            } else if (fn_8006B8F0(&sp8, "saverecord") != 0) {
                lbl_8054DD60 = 1;
            } else if (fn_8006B8F0(&sp8, "lobbatch") != 0) {
                lbl_8054DD68 = 1;
            } else if (fn_8006B8F0(&sp8, "scriptretail") != 0) {
                lbl_8054DD6C = 1;
            } else if (fn_8006B8F0(&sp8, "savebackup") == 0) {
                if (fn_8006B8F0(&sp8, "inputfile") != 0) {
                    lbl_8054DB68 = 1;
                    int n = 0;
                    while (*sp8 == 0x0a || *sp8 == 0x0d || *sp8 == 0x20 || *sp8 == 9) sp8++;
                    if (*sp8 == '"') {
                        char* q = sp8 + 1;
                        sp8 = q;
                        for (;;) {
                            char t = *q;
                            if (t == '"') break;
                            if (t == 0) { fn_800068C0("not matching the second quote for the inputfile command"); break; }
                            lbl_80449C10[n++] = t;
                            q++;
                            sp8 = q;
                        }
                        sp8 += 1;
                    } else {
                        char* q = sp8;
                        for (;;) {
                            char t = *q;
                            if (!(t != 0x0a && t != 0x0d && t != 0x20 && t != 9 && t != 0)) break;
                            lbl_80449C10[n++] = t;
                            q++;
                            sp8 = q;
                        }
                    }
                    lbl_80449C10[n] = 0;
                    fn_8003C134(lbl_804A0F70, lbl_80449C10);
                } else if (fn_8006B8F0(&sp8, "outputdir") != 0) {
                    int n = 0;
                    while (*sp8 == 0x0a || *sp8 == 0x0d || *sp8 == 0x20 || *sp8 == 9) sp8++;
                    if (*sp8 == '"') {
                        char* q = sp8 + 1;
                        sp8 = q;
                        for (;;) {
                            char t = *q;
                            if (t == '"') break;
                            if (t == 0) { fn_800068C0("not matching the second quote for the outputDir command"); break; }
                            lbl_8044A010[n++] = t;
                            q++;
                            sp8 = q;
                        }
                        sp8 += 1;
                    } else {
                        char* q = sp8;
                        for (;;) {
                            char t = *q;
                            if (!(t != 0x0a && t != 0x0d && t != 0x20 && t != 9 && t != 0)) break;
                            lbl_8044A010[n++] = t;
                            q++;
                            sp8 = q;
                        }
                    }
                    lbl_8044A010[n] = 0;
                } else {
                    while (*sp8 != 0 && *sp8 != 0x0a && *sp8 != 0x0d && *sp8 != 0x20 && *sp8 != 9) sp8++;
                }
            }
        }
    }
}
