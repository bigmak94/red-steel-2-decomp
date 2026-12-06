// Script API: SCR pint/pfloat natives, the LOA callbacks, signal and stock resolution and the name lookups,
// main.dol 0x800D78B8-0x800DA784 (packet D0548, part of a larger TU).
#include "LyN/lyn.h"

struct OBJ;
struct BIG;
struct MDF;
struct ViD_tt_Stock_;
struct SCR_tt_Signal_;
struct SCR_tt_Var_ {
    unsigned long count;             // +0x00
    unsigned long f4;                // +0x04
    unsigned long f8;                // +0x08
    unsigned long fC;                // +0x0C
    unsigned long size10;            // +0x10
    unsigned long f14;               // +0x14
    unsigned long f18;               // +0x18
    unsigned long f1c;               // +0x1C
    char* buf20;                     // +0x20 (resolved buffer)
    char* entries;                   // +0x24 (0x2C-byte entries)
};
// Variable entry (0x2C bytes): type word, sub-type word, size words, a sub-variable table at +0x28.
struct SCR_VarEnt_ {
    unsigned long w0;                // +0x00 type word
    unsigned long w4;                // +0x04 sub-type word
    unsigned long w8;                // +0x08 size
    unsigned long wC;                // +0x0C byte size of the data
    unsigned long w10;               // +0x10
    unsigned long w14;               // +0x14
    unsigned long w18;               // +0x18
    char* p1C;                       // +0x1C string
    unsigned short u20;              // +0x20
    unsigned char u22;               // +0x22
    unsigned char u23;               // +0x23
    unsigned char u24;               // +0x24
    char pad25[3];
    SCR_tt_Var_* sub;                // +0x28
};

// LOA reference: +4 word (stored into the instance), +8 owning OBJ.
struct LOA_tt_Ref { char pad0[4]; unsigned long f4; OBJ* f8; };

// SCR instance (script module object): vtable slot 0 at +8, count at +8 is read via the virtual table header.
struct SCR_Inst_ {
    virtual void f0(long a);
    char pad4[4];
    unsigned short count;            // +0x08
    char pad_a[0xC8 - 0xA];
    void* f0c8;                      // +0xC8 (pt_LoadVars result)
    void* f0cc;                      // +0xCC
    char pad_d0[0x160 - 0xD0];
    unsigned long f160;              // +0x160 (LOA ref word)
};

extern "C" long fn_8007E2C0();                                     // VM pop (long)
extern "C" void fn_8007E434(long v);                               // VM push (long)
extern "C" float fn_8007F238();                                    // VM pop (float)
extern "C" void fn_8007F298(float v);                              // VM push (float)
void SCR_ResetStack();
long SCR_u32_GetRankID(unsigned long v);
long STD_strcmp(const char* a, const char* b);
long STD_strcmpi(const char* a, const char* b);
void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();
extern "C" long fn_800CE3C0();                                     // current rank id
extern "C" long fn_80165678();                                     // (signal support check, nonzero = alternate lookup)
extern "C" void* fn_80165808(void* tbl, char* name);               // alternate table lookup by name
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" long fn_800312A4(void* a, void* b, void* cb, void* c, long d);
extern "C" long fn_8003101C(BIG* big, LOA_tt_Ref* r, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" unsigned long fn_8002CCDC(void** slot, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_8002D9B8(void* dst, void** stream, unsigned long n, unsigned long kind, unsigned long flags);
extern "C" void fn_8002DD9C(void* a, void** stream, unsigned long n, unsigned long flags);
extern "C" unsigned long fn_801657C4(unsigned long name);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void* fn_80007368(void* heap);
extern "C" void fn_8002D720(void* dst, void** stream, unsigned long n, unsigned long kind, unsigned long flags);
extern "C" long fn_801216E8(SCR_Inst_* obj, void* handle, unsigned long ref);
extern "C" void fn_801217E8(SCR_Inst_* obj, unsigned long ref);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void* LOA_pt_KeySearchAddress(unsigned long key, unsigned long zero);

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_804B2904[0x28];                  // type rank table: entry base pointer at +0, entry stride at +4
extern BIG* lbl_8054DD80;                        // BIG file (script data archive)
extern void* lbl_8054DD84;                       // universe (ViD manager)

// SCR type rank entry: flags word at +0xC (bit 1 = type key info).
struct SCR_RankEnt_ { char pad[0xC]; unsigned long flags; };

// Signal record (0x54 bytes): key word at +0, name at +4, keys at +0x44 / +0x48, resolved entries at +0x4C / +0x50.
struct SCR_tt_Signal_ {
    unsigned long f0;
    char name[0x40];
    unsigned long f44;
    unsigned long f48;
    void* f4c;
    void* f50;
};
// LOA table header (pointed to by the key search): count at +4, entries at +8, alternate table at +0xC.
struct SCR_LoaTbl_ { unsigned long w0; unsigned short count; unsigned short w6; char* entries; void* alt; };
struct SCR_LoaEnt_ { char pad[0xA]; unsigned short flags; char* name; };
// LOA function record (0x50 bytes): the variable table at +0, a u32 list at +4, a name at +8, flags at +0x48 / +0x4A.
struct SCR_Fn_ { void* f0; unsigned long* f4; char name[0x40]; unsigned short f48; unsigned short f4a; unsigned long f4c; };
// Variable header (pointed to by the record's +0): a word at +0x10 holds the variable count.
struct SCR_VarHdr_ { char pad[0x10]; unsigned long n10; };
// Data set list: count at +0, entries at +4 (0x10 bytes each: two strings, a variable pointer, a word).
struct SCR_DSEnt_ { char* s0; char* s4; void* v8; unsigned long vc; };
struct SCR_DS_ { unsigned long n0; SCR_DSEnt_* ents; };
// Proc list record (0x18 bytes): variable table at +0, count at +4, entries at +8, a word at +0xC.
struct SCR_PL_;
struct SCR_PLEnt_ { void* f0; void** f4; unsigned short n8; unsigned short na; char* strC; SCR_PL_* back; };
struct SCR_PL_ { void* f0; unsigned short count; unsigned short w6; SCR_PLEnt_* ents; unsigned long fc; char pad[0xC]; };
// Heap block for the script module (pool = the heap info block's +0x24 word).
static void* SCR_LoaAlloc(unsigned long n) {
    return fn_800400DC(lbl_804A807C, n, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
}

// Name lookup over a 0x18-byte entry table at +0xE0 (count at +0xE4); the record's first word is a name (+0x40 = index + 1).
struct SCR_NameTbl_ { char pad[0xE0]; char* ents; unsigned long count; };
struct SCR_NameRec_ { char name[0x40]; unsigned long idx; };

struct SCR_Model_;
struct SCR_RuleList_;
struct SCR {
    static long b_TypeKeyInfo(unsigned long a, unsigned long b);
    static long b_TypeKey(unsigned long a);
    static long Load(OBJ* o, unsigned long n, void** pp);
    static long ResolveStock(ViD_tt_Stock_* s, unsigned long n, char* c);
    static void ResolveSignal(SCR_tt_Signal_* sig, unsigned long a, char* c);
    static SCR_Inst_* p_Callback_LoadInstance(LOA_tt_Ref* r);
    static SCR_Fn_* p_Callback_LoadFunction(LOA_tt_Ref* r);
    static SCR_RuleList_* p_Callback_LoadRuleList(LOA_tt_Ref* r);
    static SCR_DS_* p_Callback_LoadDataSetList(LOA_tt_Ref* r);
    static void DestroyVars(SCR_tt_Var_* v);
    static unsigned long* pu32_NextNode(unsigned long* node);
    static void ResolveOneBuf(SCR_tt_Var_* v, unsigned char* buf);
    static void ResolveVarsRefs(SCR_tt_Var_* a, void* b, unsigned char* c, unsigned long d);
    static SCR_tt_Var_* pt_LoadVars(void** a, unsigned long b, unsigned long c);
    static SCR_Model_* p_Callback_LoadModel(LOA_tt_Ref* r);
    static SCR_Inst_* po_GetNewSCRInstance(OBJ* o, MDF* m);
};

struct ViD {
    static long ResolveStock(BIG* b, ViD_tt_Stock_* s, unsigned long n, char* c);
};

// Resolve context: the name string at +0x1C and the sub-variable table at +0x28.
struct SCR_Ctx_ { char pad[0x1C]; char* name; char pad20[0x28 - 0x20]; SCR_tt_Var_* sub; };
extern "C" void fn_80137B4C(void* u, BIG* b, unsigned char* p, unsigned long n, char* name);
// Model list vector (12 bytes): data, count, maxSize; SetMaxSize is defined elsewhere.
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    int SetMaxSize(U n);
};
struct SCR_tt_Model_;
extern TOOvector<SCR_tt_Model_*, unsigned long, 0> lbl_804B292C;   // model list
extern "C" unsigned long fn_801657A4(unsigned long name);
// Model record (0x444 bytes): a 12-byte entry list (w0 value, w1 flags, w2 type) is read into typed tables.
struct SCR_Model_ {
    unsigned long w0;                // +0x00
    char pad4[0x14];                 // +0x04
    void* p18;                       // +0x18 (type -1 slots)
    unsigned long c1c;               // +0x1C
    void* p20;                       // +0x20 (type -2 slots)
    unsigned long c24;               // +0x24
    void* p28;                       // +0x28 (type -3 slots)
    unsigned long c2c;               // +0x2C
    void* p30;                       // +0x30 (variable table)
    char pad34[0x38 - 0x34];
    long m38;                        // +0x38
    long m3c;                        // +0x3C
    unsigned long w40;               // +0x40
    unsigned long c44;               // +0x44 (type -4 count)
    void* p48;                       // +0x48 (type -4 slots)
    char pad4c[0x440 - 0x4C];
    unsigned long w440;              // +0x440
};
struct SCR_ModRec_ { unsigned long w0; unsigned long w1; unsigned long w2; };
// Rule list (0x14 bytes), rule entries (0x34 bytes) and their per-rule sub tables (0x14 bytes).
struct SCR_RuleList_;
struct SCR_RuleEnt_ {
    SCR_tt_Var_* p0;                 // +0x00
    char* p4;                        // +0x04
    unsigned short u8;               // +0x08
    unsigned short uA;               // +0x0A
    unsigned short uC;               // +0x0C
    unsigned short uE;               // +0x0E
    unsigned long pad10;             // +0x10
    unsigned long* p14;              // +0x14
    unsigned long* p18;              // +0x18
    unsigned long* p1C;              // +0x1C
    SCR_RuleList_* p20;              // +0x20
    unsigned long u24;               // +0x24
    unsigned long u28;               // +0x28
    unsigned long u2C;               // +0x2C
    unsigned long u30;               // +0x30
};
struct SCR_RuleSub_ { unsigned long u0; unsigned long* p4; unsigned long u8; unsigned long uC; unsigned long u10; };
struct SCR_RuleList_ {
    unsigned short u0;               // +0x00 (rule count)
    SCR_RuleEnt_* p4;                // +0x04
    unsigned long u8;                // +0x08
    SCR_RuleSub_* pC;                // +0x0C
    unsigned long u10;               // +0x10
};
extern "C" unsigned long fn_801657E4(unsigned long a, unsigned short b, void* c, void* d);
struct SCR2CPP {
    static long b_IsWorldEnabled();
};
struct K3D_texture { static long p_Callback_LoadTga(LOA_tt_Ref* r); };
struct EVE_tt_ListTracks;
struct EVE { static long p_Callback_LoadTrl(LOA_tt_Ref* r); static void AfterLoadingTrl(EVE_tt_ListTracks* t); };
long MTH_p_Callback_CurveLoad(LOA_tt_Ref* r);
extern "C" long fn_8026E9A0(LOA_tt_Ref* r);
extern "C" unsigned long fn_800CED10(SCR_tt_Var_* v, void* e);
void STD_InvertU32BufferEndns(unsigned long* p, unsigned long n);
extern "C" unsigned short fn_8002CC1C(void** s, unsigned long a, unsigned long b);
extern "C" unsigned char fn_8002C964(void** s, unsigned long a, unsigned long b);


extern "C" void fn_8002D9B8(void* dst, void** stream, unsigned long n, unsigned long kind, unsigned long flags);

// ---- script natives: raw pointer (pint / pfloat) access ----
unsigned long* SCR_eval_KEYWORD_pint_add(unsigned long* pc) {
    long index = fn_8007E2C0();
    unsigned long* base = (unsigned long*)fn_8007E2C0();
    fn_8007E434((long)(base + index));
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pint16_set(unsigned long* pc) {
    long v;
    long index;
    short* base;
    v = fn_8007E2C0();
    index = fn_8007E2C0();
    base = (short*)fn_8007E2C0();
    base[index] = (short)(unsigned short)v;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pint16_get(unsigned long* pc) {
    long index = fn_8007E2C0();
    short* base = (short*)fn_8007E2C0();
    fn_8007E434(base[index]);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pint16_add(unsigned long* pc) {
    long index = fn_8007E2C0();
    short* base = (short*)fn_8007E2C0();
    fn_8007E434((long)(base + index));
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pfloat_set(unsigned long* pc) {
    float v = fn_8007F238();
    long index = fn_8007E2C0();
    float* base = (float*)fn_8007E2C0();
    base[index] = v;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pfloat_get(unsigned long* pc) {
    long index = fn_8007E2C0();
    float* base = (float*)fn_8007E2C0();
    fn_8007F298(base[index]);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pfloat_add(unsigned long* pc) {
    long index = fn_8007E2C0();
    float* base = (float*)fn_8007E2C0();
    fn_8007E434((long)(base + index));
    return pc + 1;
}

// ---- LOA callbacks and resolution (in address order) ----

// Resolves every variable of a table into the output buffer: a switch on the type word, recursive for sub-tables.
// NONMATCHING: 98% register allocation of the loop counters and the entry reloads
void SCR::ResolveOneBuf(SCR_tt_Var_* v, unsigned char* buf) {
    unsigned long i = 0;
    unsigned long off = 0;
    for (; i < v->count; i++, off += 0x2C) {
        unsigned char* out = buf + fn_800CED10(v, v->entries + off);
        switch (((SCR_VarEnt_*)(v->entries + off))->w0) {
        case 0x4D0000: {
            unsigned long n = *(unsigned long*)(out + 8);
            if (n != 0) {
                *(void**)(out + 0xC) = SCR_LoaAlloc(n);
                memcpy(*(void**)(out + 0xC), out + 0x14, n);
                if (((SCR_VarEnt_*)(v->entries + off))->w4 == 0x2F0000 && ((SCR_VarEnt_*)(v->entries + off))->sub != 0) {
                    unsigned long j = 0;
                    for (; j < ((SCR_VarEnt_*)(v->entries + off))->wC / ((SCR_VarEnt_*)(v->entries + off))->sub->size10; j++) {
                        SCR::ResolveOneBuf(((SCR_VarEnt_*)(v->entries + off))->sub, out + j * ((SCR_VarEnt_*)(v->entries + off))->sub->size10);
                    }
                }
            } else {
                if (*(void**)(out + 0xC) != 0) fn_800403C4(lbl_804A807C, *(void**)(out + 0xC));
                *(void**)(out + 0xC) = 0;
            }
            break;
        }
        case 0x2F0000:
            if (((SCR_VarEnt_*)(v->entries + off))->sub != 0) {
                unsigned long j = 0;
                for (; j < ((SCR_VarEnt_*)(v->entries + off))->wC / ((SCR_VarEnt_*)(v->entries + off))->sub->size10; j++) {
                    SCR::ResolveOneBuf(((SCR_VarEnt_*)(v->entries + off))->sub, out + j * ((SCR_VarEnt_*)(v->entries + off))->sub->size10);
                }
            }
            break;
        case 0x4C0000: {
            unsigned long k = 0;
            unsigned long j = 0;
            for (; j < (((SCR_VarEnt_*)(v->entries + off))->wC >> 2); j++, k += 4) {
                if (*(void**)(out + k) != 0) fn_800312A4(*(void**)(out + k), out + k, (void*)&K3D_texture::p_Callback_LoadTga, lbl_8054DD80, 0);
            }
            break;
        }
        case 0x210000: {
            unsigned long k = 0;
            unsigned long j = 0;
            for (; j < (((SCR_VarEnt_*)(v->entries + off))->wC >> 2); j++, k += 4) {
                if (*(void**)(out + k) != 0) fn_800312A4(*(void**)(out + k), out + k, (void*)&MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
            }
            break;
        }
        case 0x690000: {
            unsigned long k = 0;
            unsigned long j = 0;
            for (; j < (((SCR_VarEnt_*)(v->entries + off))->wC >> 2); j++, k += 4) {
                if (*(void**)(out + k) != 0) fn_800312A4(*(void**)(out + k), out + k, (void*)&fn_8026E9A0, lbl_8054DD80, 0);
            }
            break;
        }
        case 0x4A0000:
        case 0x370000: {
            unsigned long k = 0;
            unsigned long j = 0;
            for (; j < (((SCR_VarEnt_*)(v->entries + off))->wC >> 2); j++, k += 4) {
                if (*(void**)(out + k) != 0) fn_800312A4(*(void**)(out + k), out + k, (void*)&EVE::p_Callback_LoadTrl, lbl_8054DD80, 0);
            }
            break;
        }
        case 0x340000:
            STD_InvertU32BufferEndns((unsigned long*)out, 0x10);
            break;
        case 0x3B0000: {
            unsigned long t0 = *(unsigned long*)out;
            *(unsigned long*)out = __lwbrx(&t0, 0);
            unsigned short t1 = *(unsigned short*)out;
            *(unsigned short*)out = __lhbrx(&t1, 0);
            unsigned short t2 = *(unsigned short*)(out + 2);
            *(unsigned short*)(out + 2) = __lhbrx(&t2, 0);
            break;
        }
        case 0x3C0000:
            STD_InvertU32BufferEndns((unsigned long*)(out + 4), 0x10);
            break;
        case 0x310000: {
            unsigned long j = 0;
            for (; j < ((SCR_VarEnt_*)(v->entries + off))->wC / 0xE0; j++) {
                STD_InvertU32BufferEndns((unsigned long*)(out + 4), 0x10);
                out += 0xE0;
            }
            break;
        }
        case 0x550000:
            STD_InvertU32BufferEndns((unsigned long*)out, 0x10);
            break;
        }
    }
}

// Loads one variable table (header, entries, data) from the stream; a sub-table is loaded recursively.
// NONMATCHING: 96% register allocation of the entry locals; the stream reads and the switch match
SCR_tt_Var_* SCR::pt_LoadVars(void** arg0, unsigned long arg1, unsigned long arg2) {
    void* sp8 = *arg0;
    unsigned long r18 = arg1;
    unsigned long r19 = arg2;
    SCR_tt_Var_* r27 = 0;
    unsigned long r20 = (unsigned long)-1;
    unsigned long r21 = (unsigned long)-1;
    unsigned long r22 = (unsigned long)-1;
    unsigned long r23;
    unsigned long r24;
    unsigned long r25;
    unsigned long r26;
    if (arg1 == 0xFFFFFFFFUL) r18 = fn_8002CCDC(&sp8, 2, 0, 0);
    unsigned long magic = r18 + 0x3F220000UL;
    r26 = 0;
    if (magic == 0xC0DEUL) {
        r20 = fn_8002CCDC(&sp8, 2, 0, 0);
        r22 = r20;
        r21 = r22;
        r18 = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (magic == 0xC0DFUL) {
        r20 = fn_8002CCDC(&sp8, 2, 0, 0);
        r22 = r20;
        r21 = r22;
        r18 = fn_8002CCDC(&sp8, 2, 0, 0);
        r26 = fn_8002CCDC(&sp8, 2, 0, 0);
    } else if (magic == 0xC0EFUL) {
        r26 = fn_8002CCDC(&sp8, 2, 0, 0);
        r18 = fn_8002CCDC(&sp8, 2, 0, 0);
        r21 = fn_8002CCDC(&sp8, 2, 0, 0);
        r20 = fn_8002CCDC(&sp8, 2, 0, 0);
        r22 = fn_8002CCDC(&sp8, 2, 0, 0);
    }
    if (r18 != 0) {
        r27 = (SCR_tt_Var_*)fn_800400DC(lbl_804A807C, 0x28, (void*)1);
        r27->fC = r21;
        r27->f4 = r20;
        r27->f8 = r22;
        r27->count = r18;
        r27->entries = (char*)fn_800400DC(lbl_804A807C, r27->count * 0x2C, (void*)1);
        r25 = 0;
        for (; r25 < r27->count; r25++) {
            unsigned long idx = fn_8002CCDC(&sp8, 2, 0, 0) * 0x2C;
            ((SCR_VarEnt_*)(r27->entries + idx))->w0 = fn_8002CCDC(&sp8, 2, 0, 0);
            if (r26 != 0) {
                ((SCR_VarEnt_*)(r27->entries + idx))->w4 = fn_8002CCDC(&sp8, 2, 0, 0);
            } else {
                ((SCR_VarEnt_*)(r27->entries + idx))->w4 = 0x10000;
            }
            if (r26 > 1) fn_8002DD9C(0, &sp8, 1, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->w8 = fn_8002CCDC(&sp8, 2, 0, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->wC = fn_8002CCDC(&sp8, 2, 0, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->w10 = fn_8002CCDC(&sp8, 2, 0, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->w14 = fn_8002CCDC(&sp8, 2, 0, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->w18 = fn_8002CCDC(&sp8, 2, 0, 0);
            unsigned long n24 = fn_8002CCDC(&sp8, 2, 0, 0);
            unsigned long n23 = fn_8002CCDC(&sp8, 2, 0, 0);
            unsigned long n22 = fn_8002CCDC(&sp8, 2, 0, 0);
            unsigned long n21 = fn_8002CCDC(&sp8, 2, 0, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->u20 = fn_8002CC1C(&sp8, 2, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->u22 = ((unsigned char (*)(void**))fn_8002C964)(&sp8);
            ((SCR_VarEnt_*)(r27->entries + idx))->u23 = ((unsigned char (*)(void**))fn_8002C964)(&sp8);
            if (r26 > 2) ((SCR_VarEnt_*)(r27->entries + idx))->u24 = fn_8002C964(&sp8, 2, 0);
            ((SCR_VarEnt_*)(r27->entries + idx))->sub = (SCR_tt_Var_*)fn_8002CCDC(&sp8, 2, 0, 0);
            if (n24 != 0) {
                ((SCR_VarEnt_*)(r27->entries + idx))->p1C = (char*)fn_800400DC(lbl_804A807C, n24 + 1, (void*)1);
                fn_8002D720(((SCR_VarEnt_*)(r27->entries + idx))->p1C, &sp8, n24, 2, 0);
                ((SCR_VarEnt_*)(r27->entries + idx))->p1C[n24] = 0;
            }
            fn_8002D720(0, &sp8, n23, 1, 0);
            fn_8002D720(0, &sp8, n22, 1, 0);
            fn_8002D720(0, &sp8, n21, 1, 0);
            unsigned long t = ((SCR_VarEnt_*)(r27->entries + idx))->w0;
            if (t == 0x2F0000UL || (r26 > 1 && t == 0x4D0000UL)) {
                unsigned long r3 = fn_8002CCDC(&sp8, 2, 0, 0);
                if (r3 == 0xABCD6666UL) {
                    ((SCR_VarEnt_*)(r27->entries + idx))->sub = 0;
                } else {
                    ((SCR_VarEnt_*)(r27->entries + idx))->sub = SCR::pt_LoadVars(&sp8, r3, r19);
                }
            }
        }
    }
    unsigned long r22b = fn_8002CCDC(&sp8, 2, 0, 0);
    unsigned long r21b = fn_8002CCDC(&sp8, 2, 0, 0);
    if (r26 > 3) {
        r23 = fn_8002CCDC(&sp8, 2, 0, 0);
        r24 = fn_8002CCDC(&sp8, 2, 0, 0);
    } else {
        r23 = r22b;
        r24 = r22b;
    }
    if (r22b != 0 || r21b != 0) {
        if (r27 == 0) {
            r27 = (SCR_tt_Var_*)SCR_LoaAlloc(0x28);
            r27->f4 = r20;
            r27->count = r18;
            r27->entries = 0;
        }
        r27->size10 = r22b;
        r27->f14 = r21b;
        r27->f1c = r23;
        r27->f18 = r24;
        r27->buf20 = 0;
        if (r27->f14 != 0) {
            unsigned long r19 = r27->size10;
            r27->buf20 = (char*)SCR_LoaAlloc(r19);
            fn_8002D9B8(r27->buf20, &sp8, (long)r27->size10 / 4, 2, 0);
        }
    }
    *arg0 = sp8;
    if (r27 == 0) return 0;
    if (r27->buf20 != 0) SCR::ResolveOneBuf(r27, (unsigned char*)r27->buf20);
    return r27;
}

// LOA function loader: reads the record header, the variable table and the name list.
// NONMATCHING: 99% register allocation of the record and the stream reads
SCR_Fn_* SCR::p_Callback_LoadFunction(LOA_tt_Ref* r) {
    void* hs;
    unsigned long tag;
    void* hs2;
    hs = (void*)fn_8003101C(lbl_8054DD80, r, &tag, 0, 0, -1);
    if (hs == 0) return 0;
    SCR_Fn_* f = (SCR_Fn_*)fn_800400DC(lbl_804A807C, 0x50, (void*)1);
    memset(f, 0, 0x50);
    if (fn_8002CCDC(&hs, 2, 0, 0) == 0xC0DEC0DE) {
        fn_8002CCDC(&hs, 2, 0, 0);
        unsigned long b = fn_8002CCDC(&hs, 2, 0, 0);
        if (b & 2) f->f4a |= 2;
        if (b & 4) f->f4a |= 4;
        unsigned long cnt = fn_8002CCDC(&hs, 2, 0, 0);
        fn_8002D720((char*)f + 8, &hs, cnt, 2, 0);
        ((char*)f)[8 + cnt] = 0;
    }
    f->f4c = 0;
    if (fn_80165678() != 0) f->f4c = fn_801657C4(r->f4);
    fn_8002CCDC(&hs, 2, 0, 0);
    fn_8002CCDC(&hs, 2, 0, 0);
    f->f0 = SCR::pt_LoadVars((void**)&hs, (unsigned long)-1, f->f4c != 0);
    hs2 = hs;
    f->f48 = 0;
    if (f->f0 != 0) f->f48 = (unsigned short)((SCR_VarHdr_*)f->f0)->n10;
    unsigned long count = fn_8002CCDC((void**)&hs2, 2, 0, 0);
    f->f4 = 0;
    if (count != 0) {
        if (f->f4c == 0) f->f4 = (unsigned long*)fn_800400DC(lbl_804A807C, count << 2, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        fn_8002D9B8(f->f4, &hs2, count, 2, 0);
    }
    fn_8002DD9C(0, &hs2, 3, 0);
    fn_8002D9B8(0, &hs2, count, 1, 0);
    return f;
}

// Proc list loader (unnamed in config, R4 name SCR::p_Callback_LoadProcList).
extern "C" SCR_PL_* fn_800D87D4(LOA_tt_Ref* r) {
    unsigned long tag;
    void* hs;
    hs = (void*)fn_8003101C(lbl_8054DD80, r, &tag, 0, 0, -1);
    if (hs == 0) return 0;
    MEM_M_PushExt(1);
    SCR_PL_* o = (SCR_PL_*)SCR_LoaAlloc(0x18);
    memset(o, 0, 0x18);
    o->f0 = SCR::pt_LoadVars((void**)&hs, (unsigned long)-1, 0);
    o->count = fn_8002CC1C(&hs, 2, 0);
    o->ents = 0;
    if (o->count != 0) {
        o->ents = (SCR_PLEnt_*)SCR_LoaAlloc(o->count * 0x14);
        SCR_PLEnt_* e = o->ents;
        for (unsigned long i = 0; i < o->count; i++, e = (SCR_PLEnt_*)((char*)e + 0x14)) {
            e->f0 = SCR::pt_LoadVars((void**)&hs, (unsigned long)-1, SCR2CPP::b_IsWorldEnabled());
            if (SCR2CPP::b_IsWorldEnabled() != 0) {
                SCR::DestroyVars((SCR_tt_Var_*)e->f0);
                e->f0 = 0;
            }
            e->n8 = 0;
            if (e->f0 != 0) e->n8 = (unsigned short)((SCR_VarHdr_*)e->f0)->n10;
            unsigned long ct = fn_8002CCDC(&hs, 2, 0, 0);
            e->strC = 0;
            if (ct != 0) {
                e->strC = (char*)SCR_LoaAlloc(ct + 1);
                fn_8002D720(e->strC, &hs, ct, 2, 0);
                e->strC[ct] = 0;
            }
            e->na = fn_8002CC1C(&hs, 2, 0);
            fn_8002DD9C(0, &hs, 1, 0);
            unsigned long c2 = fn_8002CCDC(&hs, 2, 0, 0);
            e->f4 = 0;
            if (c2 != 0) {
                if (SCR2CPP::b_IsWorldEnabled() == 0) e->f4 = (void**)SCR_LoaAlloc(c2 << 2);
                fn_8002D9B8(e->f4, &hs, c2, 2, 0);
            }
            e->back = o;
            fn_8002D9B8(0, &hs, c2, 1, 0);
        }
    }
    o->fc = fn_8002CCDC(&hs, 2, 0, 0);
    MEM_M_PopExt();
    return o;
}

// Data set list loader: a count, then per entry two optional strings and a variable table.
// NONMATCHING: 98% register allocation of the entry loop
SCR_DS_* SCR::p_Callback_LoadDataSetList(LOA_tt_Ref* r) {
    void* hs;
    unsigned long tag;
    hs = (void*)fn_8003101C(lbl_8054DD80, r, &tag, 0, 0, -1);
    if (hs == 0) return 0;
    MEM_M_PushExt(1);
    SCR_DS_* o = (SCR_DS_*)SCR_LoaAlloc(8);
    memset(o, 0, 8);
    unsigned long countA = fn_8002CCDC(&hs, 2, 0, 0);
    unsigned long n = fn_8002CCDC(&hs, 2, 0, 0);
    o->n0 = n;
    if (n != 0) {
        o->ents = (SCR_DSEnt_*)SCR_LoaAlloc(n << 4);
        for (unsigned long i = 0; i < n; i++) {
            SCR_DSEnt_* e = (SCR_DSEnt_*)((char*)o->ents + i * 0x10);
            unsigned long b = fn_8002CCDC(&hs, 2, 0, 0);
            e->s4 = 0;
            if (b != 0) {
                e->s4 = (char*)SCR_LoaAlloc(b + 1);
                fn_8002D720(e->s4, &hs, b, 2, 0);
                e->s4[b] = 0;
            }
            e->s0 = 0;
            if (countA >= 1) {
                unsigned long c = fn_8002CCDC(&hs, 2, 0, 0);
                if (c != 0) {
                    e->s0 = (char*)SCR_LoaAlloc(c + 1);
                    fn_8002D720(e->s0, &hs, c, 2, 0);
                    e->s0[c] = 0;
                }
            }
            e->v8 = SCR::pt_LoadVars((void**)&hs, (unsigned long)-1, 0);
            e->vc = 0;
        }
    }
    MEM_M_PopExt();
    return o;
}

// Rule list loader: the rules (with their variable tables and four pointer tables) and the per-rule sub tables.
// NONMATCHING: 95% register allocation of the rule loops
SCR_RuleList_* SCR::p_Callback_LoadRuleList(LOA_tt_Ref* arg0) {
    void* spC;
    void* sp8;
    sp8 = (void*)fn_8003101C(lbl_8054DD80, arg0, (unsigned long*)&spC, 0, 0, -1);
    if (sp8 == 0) return 0;
    MEM_M_PushExt(1);
    SCR_RuleList_* t = (SCR_RuleList_*)SCR_LoaAlloc(0x14);
    memset(t, 0, 0x14);
    unsigned short ver = 0;
    t->u0 = fn_8002CC1C(&sp8, 2, 0);
    if (t->u0 == 0xC0DE) {
        ver = fn_8002CC1C(&sp8, 2, 0);
        t->u0 = fn_8002CC1C(&sp8, 2, 0);
    }
    t->p4 = 0;
    if (t->u0 != 0) {
        t->p4 = (SCR_RuleEnt_*)SCR_LoaAlloc(t->u0 * 0x34);
        SCR_RuleEnt_* e = t->p4;
        for (unsigned long j = 0; j < t->u0; j++, e = (SCR_RuleEnt_*)((char*)e + 0x34)) {
            e->uC = 0xFFFF;
            e->u30 = 0;
            e->u28 = 0;
            e->u2C = 0;
            if (ver >= 3) {
                e->uA = fn_8002CC1C(&sp8, 2, 0);
                e->uC = fn_8002CC1C(&sp8, 2, 0);
                e->uE = fn_8002CC1C(&sp8, 2, 0);
                if (fn_80165678() != 0) e->u30 = fn_801657E4(arg0->f4, e->uE, &e->u28, &e->u2C);
            }
            e->p0 = SCR::pt_LoadVars((void**)&sp8, (unsigned long)-1, e->u30 != 0);
            e->u8 = 0;
            if (e->p0 != 0) e->u8 = (unsigned short)e->p0->size10;
            unsigned long c = fn_8002CCDC(&sp8, 2, 0, 0);
            e->p4 = 0;
            if (c != 0) {
                e->p4 = (char*)SCR_LoaAlloc(c + 1);
                fn_8002D720(e->p4, &sp8, c, 2, 0);
                e->p4[c] = 0;
            }
            e->p20 = t;
            if (ver < 3) {
                e->uA = fn_8002CC1C(&sp8, 2, 0);
                e->uC = 0xFFFF;
                if (ver >= 1) {
                    e->uC = fn_8002CC1C(&sp8, 2, 0);
                    e->uE = fn_8002CC1C(&sp8, 2, 0);
                }
                e->u30 = 0;
                e->u28 = 0;
                e->u2C = 0;
                if (fn_80165678() != 0) e->u30 = fn_801657E4(arg0->f4, e->uE, &e->u28, &e->u2C);
            }
            unsigned long c3 = fn_8002CCDC(&sp8, 2, 0, 0);
            e->p14 = 0;
            if (c3 != 0) {
                if (e->u28 == 0) e->p14 = (unsigned long*)SCR_LoaAlloc(c3 * 4);
                fn_8002D9B8(e->p14, &sp8, c3, 2, 0);
            }
            fn_8002D9B8(0, &sp8, c3, 1, 0);
            unsigned long c4 = fn_8002CCDC(&sp8, 2, 0, 0);
            e->p18 = 0;
            if (c4 != 0) {
                if (e->u2C == 0) e->p18 = (unsigned long*)SCR_LoaAlloc(c4 * 4);
                fn_8002D9B8(e->p18, &sp8, c4, 2, 0);
            }
            fn_8002D9B8(0, &sp8, c4, 1, 0);
            unsigned long c5 = fn_8002CCDC(&sp8, 2, 0, 0);
            e->p1C = 0;
            if (c5 != 0) {
                if (e->u30 == 0) e->p1C = (unsigned long*)SCR_LoaAlloc(c5 * 4);
                fn_8002D9B8(e->p1C, &sp8, c5, 2, 0);
            }
            fn_8002D9B8(0, &sp8, c5, 1, 0);
            e->u24 = 0;
            if (ver >= 2) {
                e->u24 = fn_8002CC1C(&sp8, 2, 0);
                fn_8002CC1C(&sp8, 2, 0);
            }
        }
    }
    t->u10 = 0;
    t->pC = 0;
    if (ver >= 1) {
        t->u10 = fn_8002CCDC(&sp8, 2, 0, 0);
        if (t->u10 != 0) {
            t->pC = (SCR_RuleSub_*)SCR_LoaAlloc(t->u10 * 0x14);
            unsigned long off = 0;
            for (unsigned long j = 0; j < t->u10; j++) {
                SCR_RuleSub_* sb = (SCR_RuleSub_*)((char*)t->pC + off);
                sb->u8 = fn_8002CCDC(&sp8, 2, 0, 0);
                sb->u0 = 0;
                off += 0x14;
                sb->p4 = 0;
            }
            SCR_RuleEnt_* e = t->p4;
            for (unsigned long j = 0; j < t->u0; j++, e = (SCR_RuleEnt_*)((char*)e + 0x34)) {
                if (e->uC != 0xFFFFFFFFUL && e->uC < t->u10) {
                    ((SCR_RuleSub_*)((char*)t->pC + e->uC * 0x14))->u0 += 1;
                }
            }
            off = 0;
            for (unsigned long j = 0; j < t->u10; j++, off += 0x14) {
                unsigned long cnt = ((SCR_RuleSub_*)((char*)t->pC + off))->u0;
                if (cnt != 0) ((SCR_RuleSub_*)((char*)t->pC + off))->p4 = (unsigned long*)SCR_LoaAlloc(cnt * 4);
            }
            unsigned long* cur = (unsigned long*)SCR_LoaAlloc(t->u10 * 4);
            memset(cur, 0, t->u10 * 4);
            e = t->p4;
            for (unsigned long j = 0; j < t->u0; j++, e = (SCR_RuleEnt_*)((char*)e + 0x34)) {
                if (e->uC != 0xFFFFFFFFUL && e->uC < t->u10) {
                    ((SCR_RuleSub_*)((char*)t->pC + e->uC * 0x14))->p4[cur[e->uC]] = (unsigned long)e;
                    cur[e->uC] = cur[e->uC] + 1;
                }
            }
            fn_800403C4(lbl_804A807C, cur);
        }
    }
    t->u8 = fn_8002CCDC(&sp8, 2, 0, 0);
    MEM_M_PopExt();
    return t;
}

// Model loader: the model record, its variable table and four slot tables (functions, proc lists, rule lists,
// data set lists), each filled by a callback.
// NONMATCHING: 92% register allocation of the record loops
SCR_Model_* SCR::p_Callback_LoadModel(LOA_tt_Ref* arg0) {
    void* spC;
    unsigned long sp8;
    spC = (void*)fn_8003101C(lbl_8054DD80, arg0, &sp8, 0, 0, -1);
    if (spC == 0) return 0;
    MEM_M_PushExt(1);
    SCR_Model_* m = (SCR_Model_*)SCR_LoaAlloc(0x444);
    memset(m, 0, 0x444);
    int ok;
    if (lbl_804B292C.data == 0 || lbl_804B292C.count == lbl_804B292C.maxSize) {
        unsigned long n4 = ((lbl_804B292C.maxSize * 3) >> 1) + 4;
        unsigned long t5 = lbl_804B292C.maxSize * 2;
        if (n4 > t5) n4 = t5;
        if (n4 < 4) n4 = 4;
        ok = lbl_804B292C.SetMaxSize(n4);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        lbl_804B292C.data[lbl_804B292C.count] = (SCR_tt_Model_*)m;
        unsigned long c27 = lbl_804B292C.count + 1;
        if (c27 > lbl_804B292C.maxSize) lbl_804B292C.SetMaxSize(c27);
        lbl_804B292C.count = c27;
    }
    unsigned long cv = fn_8002CCDC(&spC, 2, 0, 0);
    m->w0 = 0;
    if (cv != 0) fn_800312A4((void*)cv, m, (void*)&SCR::p_Callback_LoadModel, 0, 0);
    m->p30 = (void*)SCR::pt_LoadVars((void**)&spC, (unsigned long)-1, 0);
    memset((char*)m + 4, 0, 0x14);
    unsigned long n4b = fn_8002CCDC(&spC, 2, 0, 0);
    fn_8002D9B8((char*)m + 4, &spC, n4b, 2, 0);
    fn_8002D720((char*)m + 0x4C, &spC, 0x80, 2, 0);
    fn_8002D720((char*)m + 0xCC, &spC, 0x80, 2, 0);
    fn_8002D720(0, &spC, 0x80, 1, 0);
    fn_8002D720(0, &spC, 0x80, 1, 0);
    SCR_ModRec_* arr = (SCR_ModRec_*)fn_8003101C(lbl_8054DD80, arg0, &sp8, 1, 0, -1);
    if (arr == 0) {
        MEM_M_PopExt();
        return 0;
    }
    m->c1c = 0;
    m->c24 = 0;
    m->c2c = 0;
    m->c44 = 0;
    m->m38 = -1;
    m->m3c = -1;
    unsigned long i = 0;
    unsigned long off = 0;
    for (; i < sp8; i++, off += 0xC) {
        SCR_ModRec_* r = (SCR_ModRec_*)((char*)arr + off);
        if (r->w0 != 0 && (r->w1 & 0x10000000UL) == 0) {
            if (r->w2 == 0xFFFFFFFFUL) m->c1c++;
            if (r->w2 == 0xFFFFFFFEUL) m->c24++;
            if (r->w2 == 0xFFFFFFFDUL) m->c2c++;
            if (r->w2 == 0xFFFFFFFCUL) m->c44++;
        }
    }
    m->p18 = 0;
    if (m->c1c != 0) m->p18 = SCR_LoaAlloc(m->c1c * 4);
    m->p20 = 0;
    if (m->c24 != 0) m->p20 = SCR_LoaAlloc(m->c24 * 4);
    m->p28 = 0;
    if (m->c2c != 0) m->p28 = SCR_LoaAlloc(m->c2c * 4);
    m->p48 = 0;
    if (m->c44 != 0) m->p48 = SCR_LoaAlloc(m->c44 * 4);
    unsigned long k;
    unsigned long j;
    k = 0;
    off = 0;
    for (i = 0; i < sp8; i++, off += 0xC) {
        SCR_ModRec_* r = (SCR_ModRec_*)((char*)arr + off);
        if (r->w0 != 0 && (r->w1 & 0x10000000UL) == 0 && r->w2 == 0xFFFFFFFFUL) {
            fn_800312A4((void*)r->w0, (char*)m->p18 + k * 4, (void*)&SCR::p_Callback_LoadFunction, 0, 0);
            k++;
        }
    }
    j = 0;
    off = 0;
    for (i = 0; i < sp8; i++, off += 0xC) {
        SCR_ModRec_* r = (SCR_ModRec_*)((char*)arr + off);
        if (r->w0 != 0 && (r->w1 & 0x10000000UL) == 0 && r->w2 == 0xFFFFFFFEUL) {
            fn_800312A4((void*)r->w0, (char*)m->p20 + j * 4, (void*)&fn_800D87D4, 0, 0);
            j++;
        }
    }
    k = 0;
    off = 0;
    for (i = 0; i < sp8; i++, off += 0xC) {
        SCR_ModRec_* r = (SCR_ModRec_*)((char*)arr + off);
        if (r->w0 != 0 && (r->w1 & 0x10000000UL) == 0 && r->w2 == 0xFFFFFFFDUL) {
            fn_800312A4((void*)r->w0, (char*)m->p28 + k * 4, (void*)&SCR::p_Callback_LoadRuleList, 0, 0);
            k++;
        }
    }
    j = 0;
    off = 0;
    for (i = 0; i < sp8; i++, off += 0xC) {
        SCR_ModRec_* r = (SCR_ModRec_*)((char*)arr + off);
        if (r->w0 != 0 && (r->w1 & 0x10000000UL) == 0 && r->w2 == 0xFFFFFFFCUL) {
            fn_800312A4((void*)r->w0, (char*)m->p48 + j * 4, (void*)&SCR::p_Callback_LoadDataSetList, 0, 0);
            j++;
        }
    }
    m->w40 = arg0->f4;
    if (fn_80165678() != 0) m->w440 = fn_801657A4(arg0->f4);
    MEM_M_PopExt();
    return m;
}

// Instance loader: creates the SCR instance, loads its tables, and frees it again when the handle is missing.
SCR_Inst_* SCR::p_Callback_LoadInstance(LOA_tt_Ref* r) {
    SCR_Inst_* obj = SCR::po_GetNewSCRInstance(r->f8, 0);
    obj->f0c8 = 0;
    obj->f0cc = 0;
    unsigned long dummy;
    void* slot = (void*)fn_8003101C(lbl_8054DD80, r, &dummy, 0, 0, -1);
    if (slot == 0) return 0;
    MEM_M_PushExt(0x10000000);
    slot = (void*)fn_801216E8(obj, slot, r->f4);
    if (slot == 0) {
        if (obj != 0) obj->f0(1);
        MEM_M_PopExt();
        return 0;
    }
    obj->f160 = r->f4;
    unsigned long t0 = fn_8002CCDC((void**)&slot, 2, 0, 0);
    fn_800312A4((void*)t0, (void*)((char*)obj + 0x24), (void*)&SCR::p_Callback_LoadModel, 0, 0);
    obj->f0c8 = SCR::pt_LoadVars((void**)&slot, (unsigned long)-1, 0);
    if (obj->count >= 1) {
        unsigned long t = fn_8002CCDC((void**)&slot, 2, 0, 0);
        if (t != 0) fn_8002D720(0, (void**)&slot, t, 3, 0);
    }
    fn_801217E8(obj, r->f4);
    MEM_M_PopExt();
    return obj;
}

// NONMATCHING: 87% the 4th argument (r6) is passed through unset, as in the target, but the save of n differs
long SCR::Load(OBJ* o, unsigned long n, void** pp) {
    void* r6;
    fn_800312A4(pp, (void*)r6, (void*)&SCR::p_Callback_LoadInstance, (void*)n, 0);
    return 1;
}

// Script node stepping: the size of the node at p, by its type word (unnamed cases fall back to 4 bytes).
unsigned long* SCR::pu32_NextNode(unsigned long* node) {
    unsigned char* b = (unsigned char*)node;
    switch (node[0]) {
    case 0xC450000:
    case 0xC530000:
    case 0xC620000:
    case 0xC670000:
    case 0xC680000:
    case 0xC660000:
    case 0xC640000:
    case 0xC5A0000:
    case 0xC5C0000:
    case 0xC5B0000:
    case 0xC590000:
    case 0xC580000:
    case 0xC4C0000:
    case 0xC500000:
    case 0xC4E0000:
    case 0xC4D0000:
    case 0xC490000:
    case 0xC4B0000:
    case 0xC4A0000:
    case 0xC470000:
    case 0xC480000:
    case 0xC460000:
    case 0xC380000:
    case 0xC3F0000:
    case 0xC420000:
    case 0xC440000:
    case 0xC430000:
    case 0xC410000:
    case 0xC400000:
    case 0xC3C0000:
    case 0xC3E0000:
    case 0xC3D0000:
    case 0xC3A0000:
    case 0xC3B0000:
    case 0xC390000:
    case 0xC300000:
    case 0xC350000:
    case 0xC370000:
    case 0xC360000:
    case 0xC340000:
    case 0xC330000:
    case 0x8350000:
    case 0xBEE0000:
    case 0xBEF0000:
    case 0xBBA0000:
    case 0xBBD0000:
    case 0xBED0000:
    case 0xBEC0000:
    case 0xBBC0000:
    case 0xBBB0000:
    case 0x8390000:
    case 0x9F70000:
    case 0x8370000:
    case 0x8380000:
    case 0x8360000:
    case 0x8100000:
    case 0x8340000:
    case 0x8280000:
    case 0x8190000:
    case 0x8110000:
    case 0x1C0000:
    case 0x150000:
    case 0x140000:
        return (unsigned long*)(b + 8);
    case 0xC4F0000:
    case 0xC510000:
    case 0xC080000:
    case 0xC1E0000:
    case 0xBFE0000:
    case 0x430000:
        return (unsigned long*)(b + 0xC);
    case 0xC1F0000:
    case 0xC090000:
    case 0xBFF0000:
    case 0x440000:
        return (unsigned long*)(b + 0x10);
    case 0xC200000:
    case 0xC0A0000:
    case 0xC000000:
    case 0x450000:
        return (unsigned long*)(b + 0x14);
    case 0xC210000:
    case 0xC0B0000:
    case 0xC010000:
        return (unsigned long*)(b + 0x18);
    case 0xC2A0000:
    case 0xC2B0000:
    case 0xC280000:
    case 0xC290000:
        return (unsigned long*)(b + ((*(unsigned long*)(b + 0x8) * 4)) + 0xC);
    case 0xC2E0000:
    case 0x8310000:
    case 0x8220000:
        return (unsigned long*)(b + ((*(unsigned long*)(b + 0x8) * 4)) + 0xC);
    case 0x8320000:
        return (unsigned long*)(b + ((*(unsigned long*)(b + 0xC) * 4)) + 0x10);
    case 0xAFD0000:
        return (unsigned long*)(b + ((*(unsigned long*)(b + 0x10) * 4)) + 0x14);
    case 0x7D30000:
        return (unsigned long*)(b + ((*(unsigned long*)(b + 0x4) * 8)) + 8);
    case 0x5F0000:
    case 0x170000:
        return (unsigned long*)(b + ((*(unsigned long*)(b + 0x4) * 4)) + 8);
    case 0x82C0000:
    case 0x8210000:
        return (unsigned long*)(b + 0xC);
    case 0x160000:
        return (unsigned long*)(b + 0x10);
    case 0x460000:
        return (unsigned long*)(b + 0x14);
    case 0x8290000:
        return (unsigned long*)(b + 0x10);
    case 0x82A0000:
        return (unsigned long*)(b + 0x14);
    case 0x82B0000:
        return (unsigned long*)(b + 0x18);
    case 0x340000:
        return (unsigned long*)(b + 0x48);
    case 0x2AF8FFFF:
        return (unsigned long*)(b + 0x40);
    default:
        return (unsigned long*)(b + 4);
    }
}

long SCR::b_TypeKeyInfo(unsigned long a, unsigned long b) {
    long id = fn_800CE3C0();
    char* base = *(char**)lbl_804B2904;
    unsigned long stride = *(unsigned long*)(lbl_804B2904 + 4);
    SCR_RankEnt_* e = (SCR_RankEnt_*)(base + id * stride);
    return (e->flags & 2) != 0;
}

long SCR::b_TypeKey(unsigned long a) {
    long id = SCR_u32_GetRankID(a);
    char* base = *(char**)lbl_804B2904;
    unsigned long stride = *(unsigned long*)(lbl_804B2904 + 4);
    SCR_RankEnt_* e = (SCR_RankEnt_*)(base + id * stride);
    return (e->flags & 2) != 0;
}

// NONMATCHING: 99% register allocation of the signal keys and the table loop
void SCR::ResolveSignal(SCR_tt_Signal_* sig, unsigned long a, char* c) {
    if (fn_80165678() == 0) sig->f50 = 0;
    if (sig->f0 == 0) return;
    if (sig->f44 != 0) {
        void* r = LOA_pt_KeySearchAddress(sig->f44, 0);
        sig->f4c = 0;
        if (r != 0) {
            void* e = *(void**)r;
            if (*(unsigned long*)e == sig->f44) sig->f4c = (void*)fn_80076DE4(lbl_8054DD84, (char*)e + 0x18, 0, sig->f48);
            else sig->f4c = (void*)fn_80076DE4(lbl_8054DD84, (char*)e + 0x2c, 0, sig->f48);
        }
    }
    void* r2 = LOA_pt_KeySearchAddress(sig->f0, 0);
    if (r2 == 0) return;
    SCR_LoaTbl_* t = *(SCR_LoaTbl_**)r2;
    if (fn_80165678() == 0) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < t->count; i++) {
            SCR_LoaEnt_* e = (SCR_LoaEnt_*)(t->entries + off);
            if ((e->flags & 3) != 0 && STD_strcmp(e->name, sig->name) == 0) {
                sig->f50 = t->entries + off;
                return;
            }
            off += 0x14;
        }
    } else {
        void* p = fn_80165808(t->alt, sig->name);
        if (p != 0) sig->f50 = p;
    }
}

long SCR::ResolveStock(ViD_tt_Stock_* s, unsigned long n, char* c) {
    return ViD::ResolveStock(lbl_8054DD80, s, n, c);
}

// NONMATCHING: 99% register allocation of the entry offset and the loop counter
extern "C" void fn_800DA418(SCR_NameTbl_* s, SCR_NameRec_* r) {
    if (r->idx != 0) return;
    unsigned long i;
    unsigned long off = 0;
    for (i = 0; i < s->count; i++) {
        char* ent = s->ents + off;
        char* n = *(char**)(*(char**)(ent + 4) + 4);
        if (STD_strcmpi(n, (const char*)r) == 0) {
            r->idx = i + 1;
            return;
        }
        off += 0x18;
    }
}

// Resolves one record group (type switch) against the instance buffer; the 0x2F sub-tables recurse through ResolveVarsRefs.
// NONMATCHING: 95% register allocation; the word test is re-addressed by the compiler
extern "C" void fn_800DA49C(SCR_tt_Var_* a0, SCR_Ctx_* a1, unsigned long a2, unsigned long a3, unsigned char* a4, unsigned long a5, unsigned long a6) {
    unsigned char* var29 = a4;
    if (a2 != 0x210000UL && a2 != 0x4C0000UL && a2 != 0x370000UL && a2 != 0x690000UL) {
        if (a2 == 0x4A0000UL) {
            unsigned long j = 0;
            for (; j < (a3 >> 2); j++) {
                if (*(unsigned long*)var29 != 0) EVE::AfterLoadingTrl((EVE_tt_ListTracks*)*(void**)var29);
            }
            return;
        }
        if (SCR::b_TypeKey(a2) != 0) {
            unsigned long j = 0;
            unsigned long k = 0;
            for (; j < (a3 >> 2); j++, k += 4) {
                unsigned long w = *(unsigned long*)(var29 + k);
                if ((a2 != 0x190000UL || (w == 0 || w > 5)) && (a2 != 0x1A0000UL || (w & 1) == 0)) {
                    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, var29 + k, a6, a1->name);
                }
            }
            return;
        }
        if (a2 == 0x310000UL) {
            unsigned long j = 0;
            for (; j < a3 / 224UL; j++) {
                SCR::ResolveSignal((SCR_tt_Signal_*)var29, a6, a1->name);
                ViD::ResolveStock(lbl_8054DD80, (ViD_tt_Stock_*)(var29 + 0x54), a6, a1->name);
                var29 += 0xE0;
            }
            return;
        }
        if (a2 == 0x1D0000UL) {
            unsigned long j = 0;
            for (; j < a3 / 140UL; j++) {
                ViD::ResolveStock(lbl_8054DD80, (ViD_tt_Stock_*)var29, a6, a1->name);
                var29 += 0x8C;
            }
            return;
        }
        if (a2 == 0x2F0000UL) {
            if (a1->sub != 0 && a1->sub->size10 != 0) {
                unsigned long j = 0;
                for (; j < a3 / a1->sub->size10; j++) {
                    ((void (*)(SCR_tt_Var_*, void*, unsigned char*, unsigned long, unsigned long))SCR::ResolveVarsRefs)(a0, a1->sub, var29 + j * a1->sub->size10, a5, a6);
                }
            }
        }
    }
}

// SCR::ResolveVarsRefs (0x800DA6C0, 196 bytes). The asm takes five arguments (r3-r7; r7 is passed on as r9 to
// fn_800DA49C) but the config name ResolveVarsRefs__3SCRFP11SCR_tt_Var_PvPUcUl has four parameters: the symbol is
// defined extern "C" under that exact name so the fifth argument is real and the link name is unchanged.
struct SCR_VarRec_ { unsigned long w0; unsigned long w4; unsigned long size; unsigned char* ptr; };  // +0x8 size, +0xC ptr
extern "C" unsigned long fn_800CECB8(SCR_tt_Var_* v, void* e);
// NONMATCHING: 83% loop counter registers and the entry reloads after the call; the logic follows the asm
extern "C" void ResolveVarsRefs__3SCRFP11SCR_tt_Var_PvPUcUl(SCR_tt_Var_* a, SCR_tt_Var_* b, unsigned char* c, unsigned long d, unsigned long e) {
    unsigned long off = 0;
    unsigned long i = 0;
    for (; i < b->count; i++, off += 0x2C) {
        unsigned char* rv = c + fn_800CECB8(b, b->entries + off);
        unsigned char* tbl = (unsigned char*)b->entries;
        if (((SCR_VarEnt_*)(tbl + off))->w0 == 0x4D0000) {
            SCR_VarRec_* rec = (SCR_VarRec_*)rv;
            if (rec->size != 0) {
                fn_800DA49C(a, (SCR_Ctx_*)(tbl + off), ((SCR_VarEnt_*)(tbl + off))->w4, rec->size, rec->ptr, (unsigned long)rec->ptr + rec->size, e);
            }
        } else {
            fn_800DA49C(a, (SCR_Ctx_*)(tbl + off), ((SCR_VarEnt_*)(tbl + off))->w0, ((SCR_VarEnt_*)(tbl + off))->wC, rv, d, e);
        }
    }
}
