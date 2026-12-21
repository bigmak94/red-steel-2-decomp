// SND/SNK (sound instance) load and state, 0x800935A8-0x80095FFC: IFV getters, the SNK and SNK_tt_PlayerData
// constructors / reinit / destroy / copy, the key remap (fn_80094098), ChangeControlApply, the bit-stream state
// loader (fn_800944F8), the LOA load callback p_Callback_LoadSNK, AfterLoading (trigger resolve and key remap),
// the callback registration table (fn_80095448) and the script natives that call fn_80095F38. Packet D0344.
// Layouts: SNK 0x30 bytes, SNK_tt_PlayerData 0x78 bytes, SCR trigger 0xE0 bytes (a 0x1C0 block holds the
// current trigger at +0 and the default trigger at +0xE0; Reinit / AfterLoading restore from the default).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                          // engine heap (alloc fn_8001CBD8, free fn_800403C4)
extern char lbl_804B2904[0x28];                           // SNK callback table (fn_80025B18 registers)
extern void* lbl_8054DD80;                                // resource manager
extern void* lbl_8054DD84;                                // universe (ViD singleton)

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);

struct MTH_tt_TrMatrix { char pad[0x40]; MTH_tt_Matrix44 m; char pad80[0x10]; };   // 0x90; +0x40 = the matrix fn_801BC55C takes
struct SCR_tt_Trigger_ { char pad[0xe0]; };
struct SCR {
    static void ResetTrigger(SCR_tt_Trigger_* t);
    static unsigned long LoadTrigger(SCR_tt_Trigger_* t, void* res);
    static void ResolveTrigger(SCR_tt_Trigger_* t, unsigned long a, char* b);
};
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);

struct LOA_tt_Ref { char pad0[4]; unsigned long size; OBJ* obj; };     // +4 size, +8 OBJ*

// Sound library. Virtual slot i sits at 8 + 4*i.
class SLib {
public:
    virtual void vs0();
    virtual void vs1();
    virtual void vs2();
    virtual void vs3();
    virtual void vs4(unsigned long word);     // slot 4 (0x18)
    virtual void vs5();
    virtual void vs6(void* p);                // slot 6 (0x20)
    virtual void vs7(void* p);                // slot 7 (0x24)
    void* pt_GetMicroOwner(long i);
};
extern SLib* lbl_8054E004;

struct SLib_tt_SoundBank { void Reinit(); };

struct SNK_tt_Node { unsigned long w0; char pad[0xc]; SNK_tt_Node* next; };   // next at +0x10
struct SNK_tt_Entry { unsigned long n; unsigned long* a4; unsigned long* a8; };  // 12 bytes

// Byte setters of the two activation-test words (+0x00 play, +0x20 stop): low byte = test mode (0..7),
// byte 1 = flag set by fn_800944F8, byte 2 = re-arm state (0..3) read by the Reinit functions.
inline void SNK_SetByte0(unsigned long* w, unsigned long v) { *w = (*w & 0xffffff00) | v; }
inline void SNK_SetByte1(unsigned long* w, unsigned long v) { *w = (*w & 0xffff00ff) | (v << 8); }
inline void SNK_SetByte2(unsigned long* w, unsigned long v) { *w = (*w & 0xff00ffff) | (v << 16); }
inline void SNK_SetByte3(unsigned long* w, unsigned long v) { *w = (*w & 0x00ffffff) | (v << 24); }
inline void SNK_OrByte0(unsigned long* w, unsigned long v) { *w &= 0xffffff00; *w |= v; }
inline void SNK_OrByte1(unsigned long* w, unsigned long v) { *w &= 0xffff00ff; *w |= v << 8; }
// Per-instance data hanging off SNK +0x2c.
struct SNK_tt_PlayerData {
    unsigned long w00;        // +0x00 low byte = mode (0..7), bits 0 and 8 set by fn_800944F8
    unsigned long f04;
    unsigned long f08;
    char* blk0c;              // +0x0C 0x1C0 block
    float f10;
    char* blk14;              // +0x14 0x1C0 block
    unsigned short s18;
    unsigned short s1a;
    unsigned long w1c;
    unsigned long w20;        // +0x20 low byte = mode, bits 0 and 8 as w00
    unsigned long f24;
    unsigned long f28;
    char* blk2c;              // +0x2C 0x1C0 block
    float f30;
    char* blk34;              // +0x34 0x1C0 block
    unsigned short s38;
    unsigned short s3a;
    long i3c;
    long i40;
    unsigned long n44;        // element count of the arrays below
    unsigned long* arr48;
    unsigned long* arr4c;
    SNK_tt_Entry* arr50;
    unsigned long w54;
    unsigned long w58;
    unsigned long w5c;        // copied from LOA_tt_Ref +4
    SNK_tt_Node* list60;
    unsigned long w64;
    unsigned long w68;        // state: 0 idle, 1 armed, 7 ready
    float f6c;
    float f70;
    unsigned short s74;
    unsigned short s76;

    SNK_tt_PlayerData();
    void Reinit();
    void Destroy(class SNK* s);
    void Copy(const SNK_tt_PlayerData* s);
};

extern "C" void fn_80120F20(void* self);
// Base constructor is still unnamed (fn_80120F20): an empty base whose inline constructor calls it, so it runs
// before SNK's vtable store (as in CAM_800AC808 EFF).
struct SNK_Base { SNK_Base() { fn_80120F20(this); } };

class SNK : public SNK_Base {
public:
    virtual ~SNK() {}                                  // slot 0: deleting destructor
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();                                // slot 4 (0x18)
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();                               // slot 14 (0x40)
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual SNK* vf25(OBJ* o, MDF* m);                 // slot 25 (0x6C)

    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    char padv[4];                                      // vptr (+0) is the implicit member
    unsigned short s08;                                // +0x08
    unsigned short type0a;                             // +0x0A (0x16 from the ctor)
    char pad0c[0x18 - 0x0c];
    OBJ* owner;                                        // +0x18
    char pad1c[4];
    unsigned long w20;                                 // +0x20
    void* p24;                                         // +0x24 LOA ref
    void* p28;                                         // +0x28 LOA ref
    SNK_tt_PlayerData* d;                              // +0x2C

    SNK();
    float IFVGetf(long id);
    long IFVGeti(long id);
    void Reinit();
    static SNK* spo_GetNewSNKInstance(OBJ* o, MDF* m);
    SNK* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    SNK* po_Duplicate(OBJ* o, unsigned long ul, MDF* m);
    void ChangeControlApply(unsigned long a, unsigned long b);
    static SNK* p_Callback_LoadSNK(LOA_tt_Ref* ref);
    long Load(OBJ* o, unsigned long id, void** pp);
    void AfterLoading();
    unsigned long po_ResolveKeyForObj(unsigned long key) const;
    static long b_CanRegisterPlayEvent(const SNK* s);
};

// Engine free functions (C++ linkage for the named ones, the rest are fn_ extern "C").
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* t, const MTH_tt_Matrix44* m);
void MTH_TrMatrixMakeRotUsingX(MTH_tt_TrMatrix* t, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

extern "C" void* __ct__3SNKFv(void* p);
extern "C" void* __ct__17SNK_tt_PlayerDataFv(void* p);
extern "C" void fn_80120F5C(SNK* s, unsigned long a, unsigned long b);
extern "C" void fn_801210A4(SNK* s);
extern "C" void fn_8012107C(SNK* s, OBJ* o, SNK* n, unsigned long ul);
extern "C" unsigned long fn_801216E8(SNK* s, unsigned long res, unsigned long size);
extern "C" void fn_801217E8(SNK* s, unsigned long size);
extern "C" long fn_801C828C(SLib* lib, void* inst);
extern "C" void fn_80036CC0(void* m, const void* owner);
extern "C" void fn_80085184(void* m);
extern "C" void fn_801BC55C(SLib* lib, long id, const MTH_tt_Matrix44* m);   // sets micro id's matrix
extern "C" void fn_80137B4C(void* a, void* b, unsigned long* key, unsigned long c, unsigned long d);
extern "C" void fn_800312A4(unsigned long id, void* out, void* cb, unsigned long ctx, unsigned long flags);
extern "C" long fn_8003101C(void* res, LOA_tt_Ref* ref, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" unsigned long fn_8002CCDC(unsigned long* st, long bits, long a, long b);
extern "C" unsigned short fn_8002CC1C(unsigned long* st, long bits, long a);
extern "C" unsigned long fn_8002CD98(unsigned long* st, long bits, long a);
extern "C" long fn_8002C964(unsigned long* st, long bits, long a);
extern "C" float fn_8002CE54(unsigned long* st, long bits, long a);
extern "C" void fn_800068C0(const char* msg, ...);
extern "C" void fn_801E98B0();
extern "C" void fn_801D0A18();
extern "C" void fn_8009700C();
extern "C" void fn_80097244();
extern "C" void fn_800973C8();
extern "C" void fn_8009758C();
extern "C" void fn_800986B4();
extern "C" void fn_800985F8();
extern "C" void fn_800974A4();
extern "C" void fn_80097668();
extern "C" void fn_80096D90();
extern "C" void fn_800964D4();
extern "C" void fn_80096514();
extern "C" void fn_80096690();
extern "C" void fn_80096878();
extern "C" void fn_80096AC0();
extern "C" void fn_80096BFC();
extern "C" void fn_8009778C();
extern "C" void fn_8009789C();
extern "C" void fn_8009795C();
extern "C" void fn_800979BC();
extern "C" void fn_80097B24();
extern "C" void fn_80097C24();
extern "C" void fn_80097D34();
extern "C" void fn_80097DC0();
extern "C" void fn_80097E48();
extern "C" void fn_80097E88();
extern "C" void fn_80097FC8();
extern "C" void fn_800980FC();
extern "C" void fn_80098230();
extern "C" void fn_800982E4();
extern "C" void fn_8009838C();
extern "C" void fn_80098434();
extern "C" void fn_80097A48();
extern "C" void fn_80098500();
extern "C" void fn_800986EC();
extern "C" void fn_8009898C();
extern "C" void fn_80098868();
extern "C" void fn_80098E98();
extern "C" void fn_80096CB4();
extern "C" void fn_800963B8();
extern "C" void fn_80096494();
extern "C" char* fn_80095FC4(char* pc);
extern "C" void fn_80096228();
extern "C" void fn_8009609C();
extern "C" void fn_800962D0();
extern "C" void fn_80096174();
extern "C" void fn_80096378();
extern "C" void fn_80098A34();
extern "C" void fn_80098B44();
extern "C" void fn_80098AB8();
extern "C" void fn_80098C90();
extern "C" void fn_80098DA4();
extern "C" void fn_80098BC0();
extern "C" void fn_80098C58();
extern "C" void fn_80025B18(void* table, unsigned long key, void* entry);
extern "C" float fn_800966F8(unsigned long id, unsigned long word);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" unsigned long fn_8007E2C0();                                 // VM pop (long)
extern "C" MTH_tt_Vector3* fn_8007E678();                               // VM pop (vector pointer)

// ---------------------------------------------------------------------------------------------------------------
// 0x800935A8  SNK::IFVGetf(long): float variable lookup through the player data node list.
// NONMATCHING: 91.9% symbol-table case: code identical, the dead blr after the tail call is the separate 4-byte symbol fn_800935DC
float SNK::IFVGetf(long id) {
    SNK_tt_PlayerData* p = d;
    if (!p) return 0.0f;
    SNK_tt_Node* node = p->list60;
    return fn_800966F8((unsigned short)id, node ? node->w0 : 0);
}

// 0x800935DC  empty function
extern "C" void fn_800935DC() {}

// 0x800935E0  SNK::IFVGeti(long): integer lookup of the id 0xD3 through the +0x24 LOA ref.
long SNK::IFVGeti(long id) {
    if (id == 0xd3) {
        unsigned long* p = (unsigned long*)p24;
        if (p) return (long)*p;
    }
    return 0;
}

// 0x80093604  SNK::SNK()
// NONMATCHING: 99.5% code identical; the vtable is still lbl_8044A648 in the symbol file (not __vt__3SNK)
SNK::SNK() {
    type0a = 0x16;
    w20 = 0;
    p24 = 0;
    p28 = 0;
    d = 0;
}

// 0x8009365C  SNK_tt_PlayerData::SNK_tt_PlayerData()
// The two flag words are set byte by byte through inline setters (clrrwi / rlwinm chains); the store order of
// the body follows the original (w5c first, w1c / w64 / w54 / w58 last).
SNK_tt_PlayerData::SNK_tt_PlayerData() {
    w5c = 0;
    f04 = 0;
    f08 = 0;
    SNK_SetByte0(&w00, 0);
    SNK_SetByte1(&w00, 0);
    SNK_SetByte2(&w00, 0);
    SNK_SetByte3(&w00, 0);
    blk0c = 0;
    blk14 = 0;
    f10 = 0.0f;
    s18 = 0;
    SNK_SetByte0(&w20, 0);
    SNK_SetByte1(&w20, 1);
    SNK_SetByte2(&w20, 0);
    SNK_SetByte3(&w20, 0);
    f24 = 0;
    f28 = 0;
    blk2c = 0;
    blk34 = 0;
    f30 = 0.0f;
    s1a = 0;
    s38 = 0;
    s3a = 0;
    i3c = -1;
    i40 = -1;
    n44 = 0;
    arr48 = 0;
    arr4c = 0;
    arr50 = 0;
    list60 = 0;
    w68 = 0;
    f6c = 0.0f;
    f70 = 0.0f;
    s74 = 0;
    s76 = 0;
    w1c = 1;
    w64 = 0;
    w54 = 1;
    w58 = 0;
}

// 0x80093720  SNK::Reinit()
void SNK::Reinit() {
    fn_801210A4(this);
    if (d) d->Reinit();
    if (p24) ((SLib_tt_SoundBank*)p24)->Reinit();
    if (d && d->w68 == 0 && (d->w00 & 0xff) == 3 && d->f10 < 0.0f) {
        d->w68 = 1;
        unsigned long st = (d->w00 & 0xff0000) >> 16;
        if (st == 2) {
            if (!b_CanRegisterPlayEvent(this)) d->w68 = 7;
        } else if (st == 1 || st == 3) {
            if (d->s74 >= d->s18) d->w68 = 7;
        }
    }
}

// 0x8009380C  SNK_tt_PlayerData::Reinit()
void SNK_tt_PlayerData::Reinit() {
    w54 = 1;
    SNK_tt_Node* node;
    while ((node = list60) != 0) {
        list60 = node->next;
        fn_800403C4(lbl_804A807C, node);
    }
    w64 = 0;
    list60 = 0;
    unsigned long st = (w00 & 0xff0000) >> 16;
    if (st == 3) {
        w68 = 0;
    } else if (w68 != 7) {
        w68 = 0;
    }
    f6c = 0.0f;
    f70 = 0.0f;
    st = (w00 & 0xff0000) >> 16;
    if (st == 0 || st == 3) s74 = 0;
    st = (w20 & 0xff0000) >> 16;
    if (st == 0 || st == 3) s76 = 0;
    if (blk0c) memcpy(blk0c, blk0c + 0xe0, 0xe0);
    if (blk14) memcpy(blk14, blk14 + 0xe0, 0xe0);
    if (blk2c) memcpy(blk2c, blk2c + 0xe0, 0xe0);
    if (blk34) memcpy(blk34, blk34 + 0xe0, 0xe0);
}

// 0x80093954  SNK::spo_GetNewSNKInstance(OBJ*, MDF*) (static)
SNK* SNK::spo_GetNewSNKInstance(OBJ* o, MDF* m) {
    SNK* s;
    if (m) {
        s = (SNK*)m;
    } else {
        s = (SNK*)fn_8001CBD8(lbl_804A807C, 0x30);
        if (s) s = (SNK*)__ct__3SNKFv(s);
    }
    s->owner = o;
    return s;
}

// 0x800939B4  SNK::po_GetNewInstance(OBJ*, MDF*)
SNK* SNK::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewSNKInstance(o, m);
}

// 0x800939C0  SNK::Destroy(unsigned long, unsigned long)
void SNK::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) return;
    if (d) {
        d->Destroy(this);
        fn_800403C4(lbl_804A807C, d);
        d = 0;
    }
    if (p24) {
        lbl_8054E004->vs7(p24);
        p24 = 0;
    }
    if (p28) lbl_8054E004->vs6(p28);
    p28 = 0;
    fn_80120F5C(this, a, b);
    if (a) delete this;
}

// 0x80093AAC  SNK::~SNK() (deleting)
// Body is the virtual destructor declared in the class: `if (this && flag > 0) operator delete(this)`.

// 0x80093AFC  SNK_tt_PlayerData::Destroy(SNK*)
void SNK_tt_PlayerData::Destroy(SNK* s) {
    SNK_tt_Node* node;
    while ((node = list60) != 0) {
        if (node->w0 != 0 && fn_801C828C(lbl_8054E004, (void*)node->w0)) lbl_8054E004->vs4(list60->w0);
        list60 = list60->next;
        fn_800403C4(lbl_804A807C, node);
    }
    w64 = 0;
    list60 = 0;
    if (arr50) {
        for (unsigned long j = 0; j < n44; j++) {
            if (arr50[j].a4) {
                fn_800403C4(lbl_804A807C, arr50[j].a4);
                arr50[j].a4 = 0;
            }
            if (arr50[j].a8) {
                fn_800403C4(lbl_804A807C, arr50[j].a8);
                arr50[j].a8 = 0;
            }
        }
        fn_800403C4(lbl_804A807C, arr50);
        arr50 = 0;
    }
    if (arr48) fn_800403C4(lbl_804A807C, arr48);
    arr48 = 0;
    if (arr4c) fn_800403C4(lbl_804A807C, arr4c);
    arr4c = 0;
    if (blk0c) fn_800403C4(lbl_804A807C, blk0c);
    blk0c = 0;
    if (blk14) fn_800403C4(lbl_804A807C, blk14);
    blk14 = 0;
    if (blk2c) fn_800403C4(lbl_804A807C, blk2c);
    blk2c = 0;
    if (blk34) fn_800403C4(lbl_804A807C, blk34);
    blk34 = 0;
}

// 0x80093CEC  SNK::po_Duplicate(OBJ*, unsigned long, MDF*)
SNK* SNK::po_Duplicate(OBJ* o, unsigned long ul, MDF* m) {
    SNK* n = vf25(o, m);
    fn_8012107C(this, o, n, ul);
    if (p24) {
        n->p24 = p24;
        LOA_AddRefToAddress__FPvl(p24, 1);
    }
    if (p28) {
        n->p28 = p28;
        LOA_AddRefToAddress__FPvl(p28, 1);
    }
    n->w20 = w20;
    if (d) {
        SNK_tt_PlayerData* nd = (SNK_tt_PlayerData*)fn_8001CBD8(lbl_804A807C, 0x78);
        if (nd) nd = (SNK_tt_PlayerData*)__ct__17SNK_tt_PlayerDataFv(nd);
        n->d = nd;
        n->d->Copy(d);
    }
    return n;
}

// 0x80093DC4  SNK_tt_PlayerData::Copy(const SNK_tt_PlayerData*): deep copy (trigger blocks, key arrays, entries)
void SNK_tt_PlayerData::Copy(const SNK_tt_PlayerData* s) {
    w00 = s->w00;
    f04 = s->f04;
    f08 = s->f08;
    if (s->blk0c) {
        blk0c = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
        memcpy(blk0c, s->blk0c, 0x1c0);
    }
    if (s->blk14) {
        blk14 = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
        memcpy(blk14, s->blk14, 0x1c0);
    }
    f10 = 0.0f;
    s18 = s->s18;
    w20 = s->w20;
    f24 = s->f24;
    f28 = s->f28;
    f30 = s->f30;
    s1a = s->s1a;
    if (s->blk2c) {
        blk2c = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
        memcpy(blk2c, s->blk2c, 0x1c0);
    }
    if (s->blk34) {
        blk34 = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
        memcpy(blk34, s->blk34, 0x1c0);
    }
    s38 = s->s38;
    s3a = s->s3a;
    i3c = s->i3c;
    i40 = s->i40;
    n44 = s->n44;
    if (n44 != 0) {
        if (s->arr48) {
            arr48 = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->n44 * 4);
            memcpy(arr48, s->arr48, s->n44 * 4);
        }
        if (s->arr4c) {
            arr4c = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->n44 * 4);
            memcpy(arr4c, s->arr4c, s->n44 * 4);
        }
        if (s->arr50) {
            arr50 = (SNK_tt_Entry*)fn_8001CBD8(lbl_804A807C, s->n44 * 12);
            for (unsigned long j = 0; j < s->n44; j++) {
                arr50[j].n = s->arr50[j].n;
                if (s->arr50[j].a4) {
                    arr50[j].a4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->arr50[j].n * 4);
                    memcpy(arr50[j].a4, s->arr50[j].a4, s->arr50[j].n * 4);
                }
                if (s->arr50[j].a8) {
                    arr50[j].a8 = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->arr50[j].n * 4);
                    memcpy(arr50[j].a8, s->arr50[j].a8, s->arr50[j].n * 4);
                }
            }
        }
    } else {
        arr48 = 0;
        arr4c = 0;
        arr50 = 0;
    }
}

// 0x80094098  key remap: every stored key equal to oldk becomes newk (player data arrays, the 0xE0 trigger
// blocks' object fields at +0x7C..+0x8C, and the scalar key fields).
// NONMATCHING: 99.0% symbol-table case: in the target this is a 20-byte wrapper (p = s->d; if (!p) return; tail call `b +8` to a 816-byte helper
// SNK_tt_PlayerData::<helper>(oldk, newk) placed right after it, then the dead blr) that the symbol file merged into one symbol; the code below is the
// helper body and is byte-identical to it (checked with a two-function build: only the `b` offset differs). Split the symbol at 0x800940AC to match.
extern "C" void fn_80094098(SNK* s, unsigned long oldk, unsigned long newk) {
    SNK_tt_PlayerData* p = s->d;
    unsigned long i, j;
    if (!p) return;
    for (i = 0; i < p->n44; i++) {
        if (p->arr48[i] == oldk) p->arr48[i] = newk;
    }
    if (p->arr50) {
        for (j = 0; j < p->n44; j++) {
            for (i = 0; i < p->arr50[j].n; i++) {
                if (p->arr50[j].a4[i] == oldk) p->arr50[j].a4[i] = newk;
            }
        }
    }
    if (p->f08 == oldk) p->f08 = newk;
    if (p->f28 == oldk) p->f28 = newk;
    if (p->i3c == oldk) p->i3c = newk;
#define SNK_REMAP_FIELD(fld, off)                                                                   \
    { unsigned long* q = (unsigned long*)((char*)p->fld + k * 0xe0 + (off));                        \
      if (*q == oldk) *q = newk; }
#define SNK_REMAP_BLOCK(fld)                                                                        \
    if (p->fld) {                                                                                   \
        for (int k = 0; k < 2; k++) {                                                               \
            SNK_REMAP_FIELD(fld, 0x7c)                                                              \
            SNK_REMAP_FIELD(fld, 0x80)                                                              \
            SNK_REMAP_FIELD(fld, 0x84)                                                              \
            SNK_REMAP_FIELD(fld, 0x88)                                                              \
            SNK_REMAP_FIELD(fld, 0x8c)                                                              \
        }                                                                                           \
    }
    SNK_REMAP_BLOCK(blk0c)
    SNK_REMAP_BLOCK(blk14)
    SNK_REMAP_BLOCK(blk2c)
    SNK_REMAP_BLOCK(blk34)
#undef SNK_REMAP_BLOCK
#undef SNK_REMAP_FIELD
}

// 0x800943DC  SNK::ChangeControlApply(unsigned long, unsigned long)
// NONMATCHING: 98.5% the b == 0 owner test branches out (beq + b) where ours uses one bne
void SNK::ChangeControlApply(unsigned long a, unsigned long b) {
    SNK_tt_PlayerData* p = d;
    if (!p) return;
    if (b != 0 && (*(unsigned long*)((char*)owner + 0x14) & 0x400) == 0) return;
    if (b == 0 && (*(unsigned long*)((char*)owner + 0x18) & 0x10000)) return;
    if (a != 0) {
        p->w54 = 1;
        return;
    }
    p->w54 = 0;
    d->w58 = 1;
    unsigned long mode = d->w20 & 0xff;
    if (mode == 5 || mode == 6) {
        long n = 0;
        do {
            vf14();
            n++;
            unsigned long st = d->w68;
            if (st <= 1 || st == 7 || st == 4) break;
        } while (n < 10);
        if (n >= 10) vf4();
    }
    d->w58 = 0;
}

// 0x800944F8  bit-stream loader of the SNK state: reads the mode words and the PlayerData fields.
// Returns the (advanced) stream value.
// The 16-bit reads stay unsigned short locals (clrlwi at each use); every field goes through s->d.
extern "C" unsigned long fn_800944F8(SNK* s, unsigned long stream) {
    unsigned long st = stream;
    unsigned long a = fn_8002CCDC(&st, 2, 0, 0);
    unsigned short bb = fn_8002CC1C(&st, 2, 0);
    unsigned short cc = fn_8002CC1C(&st, 2, 0);
    unsigned short dd = fn_8002CC1C(&st, 2, 0);
    unsigned short ee = fn_8002CC1C(&st, 2, 0);
    unsigned short ff = fn_8002CC1C(&st, 2, 0);
    unsigned long g = fn_8002CCDC(&st, 2, 0, 0);
    unsigned long h = fn_8002CCDC(&st, 2, 0, 0);
    unsigned long t = fn_8002CCDC(&st, 2, 0, 0);
    if ((t - 1) <= 2 || (t - 5) <= 1) {
        s->w20 = h;
        if (h) fn_800312A4(h, &s->p28, (void*)fn_801E98B0, t, 0);
    } else {
        s->w20 = g;
        if (g) fn_800312A4(g, &s->p24, (void*)fn_801D0A18, 0, 0);
    }
    SNK_tt_PlayerData* p = (SNK_tt_PlayerData*)fn_8001CBD8(lbl_804A807C, 0x78);
    if (p) p = (SNK_tt_PlayerData*)__ct__17SNK_tt_PlayerDataFv(p);
    s->d = p;
    if (a & 1) {
        SNK_OrByte0(&s->d->w00, 1);
        if (a & 2) {
            SNK_OrByte1(&s->d->w00, 1);
        }
        s->d->f04 = cc;
        // Both arms store the same value (an id below 100, an object key above; the compiler keeps both).
        if (bb >= 100) s->d->f08 = bb;
        else s->d->f08 = (long)bb;
    }
    if (a & 4) {
        SNK_OrByte0(&s->d->w20, 1);
        if (a & 8) {
            SNK_OrByte1(&s->d->w20, 1);
        }
        s->d->f24 = ee;
        // Both arms store the same value (an id below 100, an object key above; the compiler keeps both).
        if (dd >= 100) s->d->f28 = dd;
        else s->d->f28 = (long)dd;
    }
    if (a & 16) {
        s->d->s38 = 1;
        s->d->i3c = ff;
    }
    if (s->d && (s->d->w00 & 0xff) == 0) {
        fn_800403C4(lbl_804A807C, s->d);
        s->d = 0;
    }
    return st;
}

// 0x800947BC  SNK::p_Callback_LoadSNK(LOA_tt_Ref*) (static: passed as a function pointer to fn_800312A4)
// Locals declared up front in the original's register order; every field goes through s->d (reloaded after
// each call); the activation-test mode is `if (m == 1) ... else switch`.
SNK* SNK::p_Callback_LoadSNK(LOA_tt_Ref* ref) {
    unsigned long res;
    unsigned long tmp8;
    SCR_tt_Trigger_ tr;
    SCR_tt_Trigger_ tr2;
SNK* s;
 unsigned long n;
 unsigned long a;
 unsigned long b;
 unsigned long t;
 unsigned long v;
 SNK_tt_PlayerData* p;
 unsigned long m;
 unsigned long j;
 unsigned long k;
 SNK_tt_Entry* e;

    res = (unsigned long)fn_8003101C(lbl_8054DD80, ref, &tmp8, 0, 0, -1);
    if (!res) return 0;
    s = spo_GetNewSNKInstance(ref->obj, 0);
    res = fn_801216E8(s, res, ref->size);
    if (!res) {
        delete s;
        return 0;
    }
    n = s->s08 ? s->s08 : fn_8002CCDC(&res, 2, 0, 0);
    if (n < 4) {
        res = fn_800944F8(s, res);
        if (s->d) s->d->w5c = ref->size;
        fn_801217E8(s, ref->size);
        return s;
    }
    a = fn_8002CCDC(&res, 2, 0, 0);
    b = fn_8002CCDC(&res, 2, 0, 0);
    t = fn_8002CCDC(&res, 2, 0, 0);
    if ((t - 1) <= 2 || (t - 5) <= 2) {
        s->w20 = b;
        if (b) fn_800312A4(b, &s->p28, (void*)fn_801E98B0, t, 0);
    } else {
        s->w20 = a;
        if (a) fn_800312A4(a, &s->p24, (void*)fn_801D0A18, 0, 0);
    }
    v = fn_8002CCDC(&res, 2, 0, 0);
    if ((v & 0xff) != 0 || n < 8) {
        p = (SNK_tt_PlayerData*)fn_8001CBD8(lbl_804A807C, 0x78);
        if (p) p = (SNK_tt_PlayerData*)__ct__17SNK_tt_PlayerDataFv(p);
        s->d = p;
        s->d->w00 = v;
        s->d->w5c = ref->size;
        m = s->d->w00 & 0xff;
        if (m == 1) {
            s->d->f04 = fn_8002CCDC(&res, 2, 0, 0);
            s->d->f08 = fn_8002CCDC(&res, 2, 0, 0);
        } else switch (m) {
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        case 7:
            s->d->f04 = fn_8002CD98(&res, 2, 0);
            break;
        case 2:
            s->d->blk0c = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
            SCR::ResetTrigger((SCR_tt_Trigger_*)s->d->blk0c);
            SCR::ResetTrigger((SCR_tt_Trigger_*)(s->d->blk0c + 0xe0));
            res = SCR::LoadTrigger((SCR_tt_Trigger_*)(s->d->blk0c + 0xe0), (void*)res);
            break;
        case 0:
            break;
        default:
            fn_800068C0("[SNK]ERR5007: Unknown \"Play Activation Test\" value.\n");
        }
        if (n < 8) {
            SCR::ResetTrigger(&tr);
            res = SCR::LoadTrigger(&tr, (void*)res);
            if (SCR_IsValidTrigger_C(&tr)) {
                s->d->blk14 = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
                memcpy(s->d->blk14 + 0xe0, &tr, 0xe0);
            }
        } else if (fn_8002C964(&res, 2, 0) & 0xff) {
            s->d->blk14 = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
            SCR::ResetTrigger((SCR_tt_Trigger_*)(s->d->blk14 + 0xe0));
            res = SCR::LoadTrigger((SCR_tt_Trigger_*)(s->d->blk14 + 0xe0), (void*)res);
        }
        s->d->f10 = fn_8002CE54(&res, 2, 0);
        s->d->s18 = fn_8002CC1C(&res, 2, 0);
        s->d->s1a = fn_8002CC1C(&res, 2, 0);
        s->d->w20 = fn_8002CCDC(&res, 2, 0, 0);
        m = s->d->w20 & 0xff;
        if (m == 1) {
            s->d->f24 = fn_8002CCDC(&res, 2, 0, 0);
            s->d->f28 = fn_8002CCDC(&res, 2, 0, 0);
        } else switch (m) {
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        case 7:
            s->d->f24 = fn_8002CD98(&res, 2, 0);
            break;
        case 2:
            s->d->blk2c = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
            SCR::ResetTrigger((SCR_tt_Trigger_*)s->d->blk2c);
            SCR::ResetTrigger((SCR_tt_Trigger_*)(s->d->blk2c + 0xe0));
            res = SCR::LoadTrigger((SCR_tt_Trigger_*)(s->d->blk2c + 0xe0), (void*)res);
            break;
        case 0:
            break;
        default:
            fn_800068C0("[SNK]ERR5008: Unknown \"Stop Activation Test\" value.\n");
        }
        if (n < 8) {
            SCR::ResetTrigger(&tr2);
            res = SCR::LoadTrigger(&tr2, (void*)res);
            if (SCR_IsValidTrigger_C(&tr2)) {
                s->d->blk34 = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
                memcpy(s->d->blk34 + 0xe0, &tr2, 0xe0);
            }
        } else if (fn_8002C964(&res, 2, 0) & 0xff) {
            s->d->blk34 = (char*)fn_8001CBD8(lbl_804A807C, 0x1c0);
            SCR::ResetTrigger((SCR_tt_Trigger_*)(s->d->blk34 + 0xe0));
            res = SCR::LoadTrigger((SCR_tt_Trigger_*)(s->d->blk34 + 0xe0), (void*)res);
        }
        s->d->f30 = fn_8002CE54(&res, 2, 0);
        if (n >= 0xc) {
            s->d->s38 = fn_8002CC1C(&res, 2, 0);
            s->d->s3a = fn_8002CC1C(&res, 2, 0);
        } else {
            s->d->s38 = (unsigned short)fn_8002CCDC(&res, 2, 0, 0);
            s->d->s3a = 0;
        }
        s->d->i3c = fn_8002CCDC(&res, 2, 0, 0);
        s->d->i40 = fn_8002CCDC(&res, 2, 0, 0);
        if (n >= 5) s->d->w1c = fn_8002CCDC(&res, 2, 0, 0);
        if (n >= 6) {
            s->d->n44 = fn_8002CCDC(&res, 2, 0, 0);
            if (s->d->n44 != 0) {
                if (s->d->s38 == 3 || s->d->s38 == 4 || s->d->s38 == 5) {
                    s->d->arr48 = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->d->n44 * 4);
                    memset(s->d->arr48, 0, s->d->n44 * 4);
                    s->d->arr4c = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->d->n44 * 4);
                    memset(s->d->arr4c, 0, s->d->n44 * 4);
                    for (k = 0; k < s->d->n44; k++) {
                        s->d->arr48[k] = fn_8002CCDC(&res, 2, 0, 0);
                        s->d->arr4c[k] = fn_8002CD98(&res, 2, 0);
                    }
                } else if (s->d->s38 == 6) {
                    s->d->arr4c = (unsigned long*)fn_8001CBD8(lbl_804A807C, s->d->n44 * 4);
                    s->d->arr50 = (SNK_tt_Entry*)fn_8001CBD8(lbl_804A807C, s->d->n44 * 12);
                    for (j = 0; j < s->d->n44; j++) {
                        s->d->arr4c[j] = fn_8002CD98(&res, 2, 0);
                        e = &s->d->arr50[j];
                        e->n = fn_8002CCDC(&res, 2, 0, 0);
                        e->a4 = (unsigned long*)fn_8001CBD8(lbl_804A807C, e->n * 4);
                        memset(e->a4, 0, e->n * 4);
                        e->a8 = (unsigned long*)fn_8001CBD8(lbl_804A807C, e->n * 4);
                        memset(e->a8, 0, e->n * 4);
                        for (k = 0; k < e->n; k++) {
                            e->a4[k] = fn_8002CCDC(&res, 2, 0, 0);
                            e->a8[k] = fn_8002CD98(&res, 2, 0);
                        }
                    }
                }
            }
        }
    }
    if (s->d && (s->d->w00 & 0xff) == 0) {
        fn_800403C4(lbl_804A807C, s->d);
        s->d = 0;
    }
    fn_801217E8(s, ref->size);
    return s;
}

// 0x80095128  SNK::Load(OBJ*, unsigned long, void**): queues p_Callback_LoadSNK with the load service.
long SNK::Load(OBJ* o, unsigned long id, void** pp) {
    fn_800312A4(id, pp, (void*)p_Callback_LoadSNK, (unsigned long)o, 0);
    return 1;
}

// 0x80095168  SNK::AfterLoading(): resolve the trigger blocks and the object keys stored in the loaded data.
// The s38 dispatch is an if-chain that the compiler turns into a switch (range 3..5 tested first).
void SNK::AfterLoading() {
    if (!d) return;
    if ((d->w00 & 0xff) == 2) {
        SCR::ResolveTrigger((SCR_tt_Trigger_*)(d->blk0c + 0xe0), 0, 0);
        memcpy(d->blk0c, d->blk0c + 0xe0, 0xe0);
    }
    if (d->blk14) {
        SCR::ResolveTrigger((SCR_tt_Trigger_*)(d->blk14 + 0xe0), 0, 0);
        memcpy(d->blk14, d->blk14 + 0xe0, 0xe0);
    }
    if ((d->w20 & 0xff) == 2) {
        SCR::ResolveTrigger((SCR_tt_Trigger_*)(d->blk2c + 0xe0), 0, 0);
        memcpy(d->blk2c, d->blk2c + 0xe0, 0xe0);
    }
    if (d->blk34) {
        SCR::ResolveTrigger((SCR_tt_Trigger_*)(d->blk34 + 0xe0), 0, 0);
        memcpy(d->blk34, d->blk34 + 0xe0, 0xe0);
    }
    if ((d->w00 & 0xff) == 1) {
        if (d->f08 > 0xc7) d->f08 = po_ResolveKeyForObj(d->f08);
    }
    if ((d->w20 & 0xff) == 1) {
        if (d->f28 > 0xc7) d->f28 = po_ResolveKeyForObj(d->f28);
    }
    if (d->s38 == 2) {
        if ((unsigned long)d->i3c > 0xc7) d->i3c = (long)po_ResolveKeyForObj((unsigned long)d->i3c);
    } else if (d->s38 == 3 || d->s38 == 4 || d->s38 == 5) {
        for (unsigned long i = 0; i < d->n44; i++) {
            if (d->arr48[i] > 0xc7) d->arr48[i] = po_ResolveKeyForObj(d->arr48[i]);
        }
    } else if (d->s38 == 6) {
        for (unsigned long j = 0; j < d->n44; j++) {
            SNK_tt_Entry* e = &d->arr50[j];
            for (unsigned long i = 0; i < e->n; i++) {
                if (e->a4[i] > 0xc7) e->a4[i] = po_ResolveKeyForObj(e->a4[i]);
            }
        }
    }
}

// 0x800953E0  SNK::po_ResolveKeyForObj(unsigned long) const
unsigned long SNK::po_ResolveKeyForObj(unsigned long key) const {
    unsigned long k = key;
    if (key != 0 && key != 0xffffffff) {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &k, 0, 0);
        if (k) return k;
    }
    return 0;
}

// 0x80095440  returns 0x10
extern "C" long fn_80095440() { return 0x10; }

// 0x80095448  registers the 53 callbacks of this SNK in the table, keyed by (this->+0x0A) + (k << 16).
#define SNK_REG(fnname, k)                                                                  \
    do {                                                                                    \
        char entry[12];                                                                     \
        memset(entry, 0, 12);                                                               \
        *(void**)entry = (void*)(fnname);                                                   \
        unsigned long key_ = (unsigned long)s->type0a + ((unsigned long)(k) << 16);         \
        *(unsigned long*)(entry + 4) = key_;                                                \
        fn_80025B18(lbl_804B2904, key_, entry);                                             \
    } while (0)

extern "C" void fn_80095448(SNK* s) {
    SNK_REG(fn_8009700C, 0x1);
    SNK_REG(fn_80097244, 0x2);
    SNK_REG(fn_800973C8, 0x3);
    SNK_REG(fn_8009758C, 0x4);
    SNK_REG(fn_800986B4, 0x5);
    SNK_REG(fn_800985F8, 0x6);
    SNK_REG(fn_800974A4, 0x7);
    SNK_REG(fn_80097668, 0x8);
    SNK_REG(fn_80096D90, 0x9);
    SNK_REG(fn_800964D4, 0xa);
    SNK_REG(fn_80096514, 0x14);
    SNK_REG(fn_80096690, 0x1e);
    SNK_REG(fn_80096878, 0x28);
    SNK_REG(fn_80096AC0, 0x32);
    SNK_REG(fn_80096BFC, 0x3c);
    SNK_REG(fn_8009778C, 0x3d);
    SNK_REG(fn_8009789C, 0x3e);
    SNK_REG(fn_8009795C, 0x3f);
    SNK_REG(fn_800979BC, 0x40);
    SNK_REG(fn_80097B24, 0x41);
    SNK_REG(fn_80097C24, 0x42);
    SNK_REG(fn_80097D34, 0x43);
    SNK_REG(fn_80097DC0, 0x44);
    SNK_REG(fn_80097E48, 0x45);
    SNK_REG(fn_80097E88, 0x46);
    SNK_REG(fn_80097FC8, 0x47);
    SNK_REG(fn_800980FC, 0x48);
    SNK_REG(fn_80098230, 0x49);
    SNK_REG(fn_800982E4, 0x4a);
    SNK_REG(fn_8009838C, 0x4b);
    SNK_REG(fn_80098434, 0x4c);
    SNK_REG(fn_80097A48, 0x4d);
    SNK_REG(fn_80098500, 0x4e);
    SNK_REG(fn_800986EC, 0x4f);
    SNK_REG(fn_8009898C, 0x50);
    SNK_REG(fn_80098868, 0x55);
    SNK_REG(fn_80098E98, 0x5a);
    SNK_REG(fn_80096CB4, 0x64);
    SNK_REG(fn_800963B8, 0x65);
    SNK_REG(fn_80096494, 0x66);
    SNK_REG(fn_80095FC4, 0x67);
    SNK_REG(fn_80096228, 0x68);
    SNK_REG(fn_8009609C, 0x69);
    SNK_REG(fn_800962D0, 0x6a);
    SNK_REG(fn_80096174, 0x6b);
    SNK_REG(fn_80096378, 0x6c);
    SNK_REG(fn_80098A34, 0x96);
    SNK_REG(fn_80098B44, 0x97);
    SNK_REG(fn_80098AB8, 0x98);
    SNK_REG(fn_80098C90, 0xa0);
    SNK_REG(fn_80098DA4, 0xa1);
    SNK_REG(fn_80098BC0, 0xb4);
    SNK_REG(fn_80098C58, 0xb5);
}

// 0x80095F38  places micro `id`: its owner's rotation, re-aimed along X from a to b, is written back as the
// micro matrix (the +0x40 matrix of the 0x90-byte TrMatrix; native helper for fn_80095FC4)
extern "C" void fn_80095F38(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_TrMatrix tr;
    MTH_tt_Matrix44 rot;
    MTH_Matrix44SetIdentity(&rot);
    void* owner = lbl_8054E004->pt_GetMicroOwner(id);
    if (owner) fn_80036CC0(&rot, owner);
    fn_80085184(&tr);
    MTH_TrMatrixSetRotation(&tr, &rot);
    MTH_TrMatrixMakeRotUsingX(&tr, a, b);
    fn_801BC55C(lbl_8054E004, id, &tr.m);
}

// 0x80095FC4  script native: pops two vectors and an id, returns pc + 4
extern "C" char* fn_80095FC4(char* pc) {
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    b = fn_8007E678();
    a = fn_8007E678();
    fn_80095F38((long)fn_8007E2C0(), a, b);
    return pc + 4;
}
