// CFG (config) variables, shadow table, swap references and the LOA reference helpers, main.dol 0x8002FD70-0x800317FC:
// CFG_GenerateVariableTable (the sorted <$...$> / variable table), CFG_QuickGetVariable (binary search of it),
// fn_800302C8 (CFG_pz_TranslatePath: <$shadow$> path expansion), the shadow table builders (CFG_ShadowAddDef,
// CFG_ShadowAddBranch, CFG_DestroyShadowTable, CFG_GenerateShadowTable), CFG_ReadTarget, the swap-reference
// readers (CFG_AddSwapRef, CFG_ReadSwapRef), LOA_b_Init, the TOOhash/TOOvector constructors and SetMaxSize
// used by the LOA tables, the loader queue (fn_8003101C LOA_p_LoadRef, fn_800312A4 LOA_MakeFileRef,
// LOA_Resolve) and the reference-count helpers on lbl_804A65DC.
// The TOOhash/TOOvector templates are the ones of CFG_800317FC.cpp (same layout).
#include "LyN/lyn.h"

struct BIG;
struct BIG_S;

struct i64_ {
    unsigned long hi;
    unsigned long lo;
};

struct BIG_tt_TmpBuffer_ {
    void* data;
    unsigned long n4;
    unsigned long cap;
};

extern "C" char lbl_804A807C[0x480];                                    // K3D heap manager
extern "C" char lbl_80424010[0x18];                                     // string pool of this unit (+0x80.. are literals)
extern "C" char lbl_804A5DD0[0x400];                                    // path scratch (no-branch translation)
extern "C" char lbl_804A61D0[0x400];                                    // path scratch (<$shadow$> translation)
extern "C" char lbl_8054F324[2];                                        // "."
extern "C" char lbl_8054F328[7];                                        // ".$hd$."
extern "C" char lbl_8054F330[2];                                        // "/"
extern "C" unsigned long lbl_8054D0F8;                                  // LOA_p_LoadRef buffer size of the last read
extern "C" char* lbl_8054DC88;                                          // the loaded CFG text
extern "C" char* lbl_8054DCA0;                                          // FindNextVariable cursor
extern "C" unsigned long lbl_8054DCA4;                                  // number of variable table entries
extern "C" char* lbl_8054DCA8;                                          // variable table: 8-byte records {key, value}
extern "C" char* lbl_8054DCAC;                                          // variable table: string block
extern "C" char** lbl_8054DCB0;                                         // shadow definitions (CFG_tt_ShadowDef*)
extern "C" unsigned long lbl_8054DCB4;                                  // number of shadow definitions
extern "C" char lbl_804240D8[0x0C];                                     // "CFG_Target" (keyword)
extern "C" char lbl_804240E8[0x10];                                     // "BIG_SwapRef[%s]"
extern "C" char lbl_804240F8[0xC0];                                     // "BIG_SwapRefList" (keyword)
extern "C" char* lbl_8054DCB8;                                          // LOA request queue (0x18-byte records)
extern "C" unsigned long lbl_8054DCBC;                                  // queue read index
extern "C" unsigned long lbl_8054DCC0;                                  // queue write index
extern "C" unsigned long lbl_8054DCC4;                                  // key being resolved

extern "C" char LOA_go_SwapRef[0x1C];
extern "C" char lbl_804241B8[0x2E];                                     // "[Loading]ERR0002: A reference key is invalid"                                   // swap-reference table

// CFG_tt_ShadowDef: 0x18 bytes, the name string is at +0 (it is passed to STD_strcmpi as a string)
struct CFG_tt_ShadowDef {
    char name[8];                                                       // +0x00
    char raw[8];                                                        // +0x08 raw data copied from BIG_ShadowRawData[name]
    unsigned short count;                                               // +0x10 number of branches
    unsigned short index;                                               // +0x12 selected branch (BIG_ShadowBranchCurr)
    char** branches;                                                    // +0x14 branch strings
};

// 8-byte record of the variable table (lbl_8054DCA8)
struct CFG_VarRec {
    char* key;                                                          // +0
    char* value;                                                        // +4
};

// 0x18-byte record of the LOA request queue (lbl_8054DCB8)
struct LOA_tt_Req {
    BIG* file;                                                          // +0x00
    unsigned long key;                                                  // +0x04
    unsigned long size;                                                 // +0x08
    unsigned long* out;                                                 // +0x0C
    void* (*cb)(LOA_tt_Req*);                                           // +0x10
    unsigned long flags;                                                // +0x14
};

// 12-byte reference record read by LOA_p_LoadRef (the key is at +4)
struct LOA_tt_Ref {
    unsigned long a0;                                                   // +0x00
    unsigned long key;                                                  // +0x04
    unsigned long a8;                                                   // +0x08
};

// 8-byte record stored in the key -> address table: +0 address, +4 reference count
struct LOA_tt_KeyAdr {
    unsigned long addr;
    unsigned long refs;
};

// TOOvector {data, count (slots), maxSize}: 12 bytes
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// TOOhash<K, V, N>: 0x1C bytes. Element = {V value, K key}
template <class K, class V, int N>
struct TOOhash {
    struct Element {
        V value;                                    // +0x00
        K key;                                      // after the value
    };
    K emptyKey;                                     // +0x00
    TOOvector<Element, unsigned long, 0> vec;       // +0x04
    unsigned long count;                            // +0x10 used elements
    unsigned long bits;                             // +0x14
    unsigned long mask;                             // +0x18
    ~TOOhash();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Create(unsigned long bitCount, K key);
    template <class KK> unsigned long KeyToIndex(KK key) const;
    Element* getPtrValue(K key);
};

typedef TOOhash<unsigned long, LOA_tt_KeyAdr, 4> LOA_HashAdr;     // lbl_804A65DC: key -> {address, reference count}
typedef TOOhash<const void*, unsigned long, 4> LOA_HashPtr;       // lbl_804A6604: address -> key

extern "C" LOA_HashAdr lbl_804A65DC;
extern "C" LOA_HashPtr lbl_804A6604;
extern "C" char lbl_804A65D0[0x0C];                                    // LOA table block (base of lbl_804A65DC / lbl_804A6604 / LOA_go_SwapRef)

extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);           // alloc
extern "C" void* fn_80040290(void* heap, unsigned long size);           // alloc
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);                       // free
extern "C" void fn_80040488(void* heap, void* p);                       // free
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8003C134(char* dst, const char* src);                // strcpy
extern "C" unsigned long fn_8003C0FC(const char* s);                    // strlen
extern "C" char* fn_8003C0BC(char* s, int c);                           // strchr
extern "C" char* fn_8003C0F4(char* s, int c);                           // strrchr
extern "C" void fn_8003C164(char* dst, const char* src, unsigned long n, int stop);
extern "C" int fn_8003C590(char* dst, const char* fmt, ...);            // sprintf
extern "C" char* fn_8003D028();                                         // exec path ("./")
extern "C" char* fn_8003D030();                                         // current path
extern "C" char* fn_8003D038(const char* path);                         // project path of the file
extern "C" void fn_8003DF10(void* base, unsigned long count, unsigned long size, int (*cmp)(const char*, const char*));
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_8002C82C(unsigned long v);
extern "C" unsigned long fn_8002CCDC(void* cursor, unsigned long size, unsigned long a, unsigned long b);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" i64_ fn_8002B628(void* self, unsigned long key);
extern "C" void* fn_8002ACD8(void* self, i64_* pos, unsigned long* outCount, unsigned long useAlloc, unsigned long heapIdx);
extern "C" void fn_80025120(void* go, unsigned long lo);
extern "C" long fn_800258C0(void* go, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80025B18(void* go, unsigned long key, unsigned long* ref);

struct CFG_tt_ShadowBranch;

// BIG (archive) members used here: 0x78 of the vtable is the virtual slot that returns the file record (BIG_Ret_)
struct BIG_Ret_ {
    unsigned long w0;                                                   // +0
    void* handle;                                                       // +4
    BIG_tt_TmpBuffer_* tb;                                              // +8
};

struct BIG_tt_Ref_;

struct BIG {
    void* pt_RefsReadFileTmpWPos(i64_ pos, unsigned long* outCount, unsigned long alloc);
    long b_RequestTmpBuf(BIG_tt_TmpBuffer_* tb, unsigned long n);
};

void Priv_Readref(BIG_tt_Ref_* r, void** out, unsigned char mode, const char* name);

int STD_strcmp(const char* a, const char* b);
int STD_strncmp(const char* a, const char* b, int n);
int STD_strcmpi(const char* a, const char* b);
char* STD_strcat(char* d, const char* s);
unsigned long STD_atox(const char* s);
char* CFG_GetVariable(const char* name);
char* CFG_FindNextVariable();
void CFG_DestroyVariableTable();
char* CFG_pz_FindKeywordParam(const char* key, unsigned long* flag, char** a, char** b);
char* CFG_GetStringTmp(const char* key, unsigned long* len);
long CFG_GetKey(const char* key, unsigned long* out);
void CFG_SetUserTarget(const char* s);
void CFG_AddSwapRef(char* arg0);
void CFG_ShadowAddDef(CFG_tt_ShadowDef* def);
void CFG_ShadowAddBranch(CFG_tt_ShadowDef* def, CFG_tt_ShadowBranch* branch);
void CFG_DestroyShadowTable();
void CFG_GenerateVariableTable(BIG_S* file);
void CFG_GenerateShadowTable();
char* CFG_QuickGetVariable(char* name);
long BIG_b_IsBinaryData();
void BIG_Throttle();
void LOA_AddAddress(unsigned long key, void* addr);
LOA_tt_KeyAdr* LOA_pt_KeySearchAddress(unsigned long key, unsigned long);
unsigned long LOA_h_SwapRef(unsigned long key);
unsigned long LOA_h_AddressSearchKey(const void* ptr, unsigned long* out);

// ---- CFG_GenerateVariableTable(file): build the variable table from the CFG text ----------------------------------
// Pass 1 finds the longest variable name (stride = longest + 1) and the entry count (starts at 4 for the built-in
// <$...$> keys). Pass 2 copies the names into the stride table, sorted with qsort. Pass 3 lays out key + value
// strings in lbl_8054DCAC and fills lbl_8054DCA8 with {key, value}. The keys are the built-in <$execpath$>,
// <$currpath$>, <$projectpath$> and <$shadow$> plus the CFG variables.
// NONMATCHING: 79% pass structure follows the asm; block layout and register allocation differ
void CFG_GenerateVariableTable(BIG_S* file) {
    CFG_DestroyVariableTable();
    lbl_8054DCA0 = lbl_8054DC88;
    unsigned long maxLen = 0x400;
    unsigned long count = 4;
    char* p = CFG_FindNextVariable();
    while (p != 0) {
        if (maxLen < fn_8003C0FC(p)) {
            maxLen = fn_8003C0FC(p);
        }
        count++;
        p = CFG_FindNextVariable();
    }
    if (count != 0) {
        unsigned long stride = maxLen + 1;
        char* table = (char*)fn_80040290(lbl_804A807C, stride * count);
        memset(table, 0, stride * count);
        lbl_8054DCA0 = lbl_8054DC88;
        p = CFG_FindNextVariable();
        lbl_8054DCA4 = 0;
        unsigned long off = 0;
        while (p != 0) {
            char* v = CFG_GetVariable(p);
            if (v != 0) {
                off = fn_8003C0FC(p) + off + 1;
                off = fn_8003C0FC(v) + off + 1;
                fn_8003C134(table + lbl_8054DCA4 * stride, p);
                lbl_8054DCA4 += 1;
            }
            p = CFG_FindNextVariable();
        }
        // built-in keys: their values are produced in pass 3
        char* k80 = lbl_80424010 + 0x80;                                // <$execpath$>
        off = fn_8003C0FC(k80) + off + 1;
        off = fn_8003C0FC(fn_8003D028()) + off + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, k80);
        lbl_8054DCA4 += 1;

        char* k8C = lbl_80424010 + 0x8C;                                // <$currpath$>
        off = fn_8003C0FC(k8C) + off + 1;
        off = fn_8003C0FC(fn_8003D030()) + off + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, k8C);
        lbl_8054DCA4 += 1;

        char* kA0 = lbl_80424010 + 0xA0;                                // <$projectpath$>
        off = fn_8003C0FC(kA0) + off + 1;
        off = fn_8003C0FC(fn_8003D038((char*)file + 4)) + off + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, kA0);
        lbl_8054DCA4 += 1;

        char* kB0 = lbl_80424010 + 0xB0;                                // <$shadow$>
        off = fn_8003C0FC(kB0) + off + 1;
        unsigned long lenBC = fn_8003C0FC(lbl_80424010 + 0xBC);         // /LyNshadow
        off = fn_8003C0FC(fn_8003D038((char*)file + 4)) + lenBC + off + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, kB0);
        lbl_8054DCA4 += 1;

        fn_8003DF10(table, lbl_8054DCA4, stride, STD_strcmp);

        lbl_8054DCAC = (char*)fn_8001CBD8(lbl_804A807C, off);
        memset(lbl_8054DCAC, 0, off);
        lbl_8054DCA8 = (char*)fn_8001CBD8(lbl_804A807C, lbl_8054DCA4 * 8);
        memset(lbl_8054DCA8, 0, lbl_8054DCA4 * 8);

        char* cursor = lbl_8054DCAC;
        unsigned long i = 0;
        unsigned long rec = 0;
        while (i < lbl_8054DCA4) {
            CFG_VarRec* r = (CFG_VarRec*)(lbl_8054DCA8 + rec);
            r->key = cursor;
            fn_8003C134(cursor, table + i * stride);
            char* value = cursor + fn_8003C0FC(cursor) + 1;
            r->value = value;
            if (STD_strcmp(r->key, k80) == 0) {
                fn_8003C134(value, fn_8003D028());
            } else if (STD_strcmp(r->key, k8C) == 0) {
                fn_8003C134(value, fn_8003D030());
            } else if (STD_strcmp(r->key, kA0) == 0) {
                fn_8003C134(value, fn_8003D038((char*)file + 4));
            } else if (STD_strcmp(r->key, kB0) == 0) {
                fn_8003C134(value, fn_8003D038((char*)file + 4));
                STD_strcat(value, lbl_80424010 + 0xBC);
            } else {
                fn_8003C134(value, CFG_GetVariable(r->key));
            }
            i += 1;
            cursor = value + fn_8003C0FC(value) + 1;
            rec += 8;
        }
        fn_80040488(lbl_804A807C, table);
    }
}

// ---- CFG_QuickGetVariable(name): binary search of the variable table, or CFG_GetVariable when it is not built --------
char* CFG_QuickGetVariable(char* name) {
    if (name == 0) {
        return 0;
    }
    if (*name != '<') {
        return 0;
    }
    if (lbl_8054DCA8 == 0) {
        return CFG_GetVariable(name);
    }
    unsigned long lo = 0;
    unsigned long hi = lbl_8054DCA4 - 1;
    if (STD_strcmp(name, ((CFG_VarRec*)lbl_8054DCA8)[0].key) < 0) {
        return 0;
    }
    if (STD_strcmp(name, ((CFG_VarRec*)lbl_8054DCA8)[hi].key) > 0) {
        return 0;
    }
    while (hi - lo > 1) {
        unsigned long mid = (lo + hi) >> 1;
        int c = STD_strcmp(name, ((CFG_VarRec*)lbl_8054DCA8)[mid].key);
        if (c == 0) {
            return ((CFG_VarRec*)lbl_8054DCA8)[mid].value;
        }
        if (c > 0) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    if (STD_strcmp(name, ((CFG_VarRec*)lbl_8054DCA8)[lo].key) == 0) {
        return ((CFG_VarRec*)lbl_8054DCA8)[lo].value;
    }
    if (STD_strcmp(name, ((CFG_VarRec*)lbl_8054DCA8)[hi].key) != 0) {
        return 0;
    }
    return ((CFG_VarRec*)lbl_8054DCA8)[hi].value;
}

// ---- fn_800302C8 (R4: CFG_pz_TranslatePath): expand a <$...$> path through the variable table and the shadow table -------
// NONMATCHING: 83% shadow branch selection and fn_8003C164 argument order unverified; block layout differs
extern "C" char* fn_800302C8(char* arg0) {
    char* var = arg0;
    if (*arg0 == '<') {
        if (STD_strncmp(arg0, lbl_80424010 + 0xB0, fn_8003C0FC(lbl_80424010 + 0xB0)) == 0) {
            char* base = CFG_QuickGetVariable(lbl_80424010 + 0xB0);
            if (base != 0) {
                fn_8003C134(lbl_804A61D0, base);
                STD_strcat(lbl_804A61D0, arg0 + fn_8003C0FC(lbl_80424010 + 0xB0));
                char* dot = fn_8003C0F4(lbl_804A61D0, '.');
                if (dot == 0) {
                    var = lbl_804A61D0;
                } else {
                    unsigned long i = 0;
                    for (; i < lbl_8054DCB4; i++) {
                        CFG_tt_ShadowDef* def = (CFG_tt_ShadowDef*)lbl_8054DCB0[i];
                        if (STD_strcmpi(dot + 1, def->name) == 0) {
                            if (def->branches != 0) {
                                char* dollar = fn_8003C0BC(lbl_804A61D0, '$');
                                if (dollar == 0) {
                                    var = lbl_804A61D0;
                                } else {
                                    fn_8003C134(dollar, def->branches[def->index]);
                                    STD_strcat(dollar, lbl_8054F324);
                                    STD_strcat(dollar, def->name);
                                    var = lbl_804A61D0;
                                }
                            } else {
                                char* ext;
                                if (lbl_804A61D0[0] == '.') {
                                    ext = fn_8003C0BC(lbl_804A61D0 + 1, '.');
                                } else {
                                    ext = fn_8003C0BC(lbl_804A61D0, '.');
                                }
                                if (ext == 0) {
                                    var = lbl_804A61D0;
                                } else if (STD_strncmp(ext, lbl_8054F328, 6) == 0) {
                                    var = lbl_804A61D0;
                                } else {
                                    char* src = ext + 2;
                                    fn_8003C134(lbl_804A61D0, CFG_QuickGetVariable(lbl_80424010 + 0xB0));
                                    STD_strcat(lbl_804A61D0, lbl_8054F330);
                                    char* o = lbl_804A61D0 + fn_8003C0FC(lbl_804A61D0);
                                    o[0] = ext[2];
                                    o[1] = src[1];
                                    o[2] = '/';
                                    o[3] = src[6];
                                    o[4] = src[7];
                                    o[5] = '/';
                                    char* o6 = o + 6;
                                    fn_8003C164(o6, src, 8, '/');
                                    o6[8] = '.';
                                    o6[9] = '$';
                                    char* s9 = src + 9;
                                    o6[0xA] = 'h';
                                    o6[0xB] = 'd';
                                    o6[0xC] = '$';
                                    o6[0xD] = '.';
                                    char* o14 = o6 + 0xE;
                                    while (*s9 != 0 && *s9 != '$' && *s9 != '.') {
                                        *o14 = *s9;
                                        o14++;
                                        s9++;
                                    }
                                    *o14 = 0;
                                    var = lbl_804A61D0;
                                }
                            }
                            return var;
                        }
                    }
                    var = lbl_804A61D0;
                }
            }
            return var;
        }
        // not a shadow path: take the name up to '>' and look it up
        char* src = arg0;
        char* dst = lbl_804A5DD0;
        while (*src != 0 && *src != '>') {
            *dst = *src;
            dst++;
            src++;
        }
        *dst = *src;
        if (*src == 0) {
            return arg0;
        }
        dst[1] = 0;
        char* v = CFG_QuickGetVariable(lbl_804A5DD0);
        if (v == 0) {
            return arg0;
        }
        fn_8003C134(lbl_804A5DD0, v);
        STD_strcat(lbl_804A5DD0, src + 1);
        var = lbl_804A5DD0;
    }
    return var;
}

// ---- CFG_ShadowAddDef(def): append a shadow definition to lbl_8054DCB0 -----------------------------------------------
// NONMATCHING: 80% register/stack layout differs (the realloc and store order follow the asm)
void CFG_ShadowAddDef(CFG_tt_ShadowDef* def) {
    char** table;
    if (lbl_8054DCB0 != 0) {
        table = (char**)fn_800404E8(lbl_804A807C, lbl_8054DCB0, (lbl_8054DCB4 + 1) * 4);
    } else {
        table = (char**)fn_8001CBD8(lbl_804A807C, 4);
    }
    lbl_8054DCB0 = table;
    table[lbl_8054DCB4] = (char*)def;
    lbl_8054DCB4 += 1;
}

// ---- CFG_ShadowAddBranch(def, branch): append a branch string to a shadow definition -----------------------------------
// NONMATCHING: 96% one extra local in the realloc path
void CFG_ShadowAddBranch(CFG_tt_ShadowDef* def, CFG_tt_ShadowBranch* branch) {
    if (def->branches != 0) {
        def->branches = (char**)fn_800404E8(lbl_804A807C, def->branches, (def->count + 1) * 4);
    } else {
        def->branches = (char**)fn_8001CBD8(lbl_804A807C, 4);
    }
    unsigned short n = def->count;
    def->branches[n] = (char*)branch;
    def->count = (unsigned short)(n + 1);
}

// ---- CFG_DestroyShadowTable(): free every shadow definition, its branches and lbl_8054DCB0 ------------------------------
// NONMATCHING: 72% loop induction (byte offsets) and reloads of lbl_8054DCB0 differ
void CFG_DestroyShadowTable() {
    unsigned long i = 0;
    while (i < lbl_8054DCB4) {
        CFG_tt_ShadowDef* def = (CFG_tt_ShadowDef*)lbl_8054DCB0[i];
        unsigned short j = 0;
        while (j < def->count) {
            fn_800403C4(lbl_804A807C, def->branches[j]);
            j++;
        }
        if (def->branches != 0) {
            fn_800403C4(lbl_804A807C, def->branches);
        }
        def->branches = 0;
        fn_800403C4(lbl_804A807C, def);
        i++;
    }
    if (lbl_8054DCB0 != 0) {
        fn_800403C4(lbl_804A807C, lbl_8054DCB0);
    }
    lbl_8054DCB0 = 0;
    lbl_8054DCB4 = 0;
}

// ---- CFG_ReadTarget(): the CFG_Target keyword sets the user target ----------------------------------------------------
void CFG_ReadTarget() {
    char* s = CFG_GetStringTmp(lbl_804240D8, 0);
    if (s != 0) {
        CFG_SetUserTarget(s);
    }
}

// ---- CFG_AddSwapRef(text): register "BIG_SwapRef[text]" in the swap table ----------------------------------------------
// NONMATCHING: 93% stack buffer layout of the format call
void CFG_AddSwapRef(char* arg0) {
    char buf[0x40];
    fn_8003C590(buf, lbl_804240E8, arg0);
    unsigned long key = STD_atox(arg0);
    unsigned long flag = 0;
    unsigned long v = (unsigned long)CFG_GetKey(buf, &flag);
    if (flag != 0) {
        fn_80025B18(LOA_go_SwapRef, key, &v);
    }
}

// ---- CFG_ReadSwapRef(): read the BIG_SwapRefList keyword, one name per ';' ---------------------------------------------
// NONMATCHING: 67% keyword parser block layout differs from the asm
void CFG_ReadSwapRef() {
    fn_80025120(LOA_go_SwapRef, 0);
    char* p = CFG_pz_FindKeywordParam(lbl_804240F8, 0, 0, 0);
    if (p != 0) {
        char buf[0x40];
        unsigned long n = 0;
        for (;;) {
            char c = *p;
            if (c == 0 || c == 10) {
                break;
            }
            if (c == ';') {
                buf[n] = 0;
                CFG_AddSwapRef(buf);
                n = 0;
                c = ' ';
            }
            if (c == ' ') {
                p++;
                while (*p == ' ' || *p == 9 || *p == 13) {
                    p++;
                }
                continue;
            }
            buf[n] = c;
            n++;
            p++;
            while (*p == ' ' || *p == 9 || *p == 13) {
                p++;
            }
        }
        if (n != 0) {
            buf[n] = 0;
            CFG_AddSwapRef(buf);
        }
    }
}

// ---- CFG_GenerateShadowTable(): build the shadow definitions and branches from the CFG text ----------------------------
// NONMATCHING: 65% keyword parsers and branch layout differ from the asm
void CFG_GenerateShadowTable() {
    CFG_DestroyShadowTable();
    char* p = CFG_pz_FindKeywordParam(lbl_80424010 + 0xF8, 0, 0, 0);
    if (p != 0) {
        CFG_tt_ShadowDef* def = (CFG_tt_ShadowDef*)fn_8001CBD8(lbl_804A807C, 0x18);
        memset(def, 0, 0x18);
        unsigned long n = 0;
        for (;;) {
            char c = *p;
            if (c == 0 || c == 10) {
                break;
            }
            if (c == ';') {
                ((char*)def)[n] = 0;
                CFG_ShadowAddDef(def);
                def = (CFG_tt_ShadowDef*)fn_8001CBD8(lbl_804A807C, 0x18);
                memset(def, 0, 0x18);
                n = 0;
                c = ' ';
            }
            if (c == ' ') {
                p++;
                while (*p == ' ' || *p == 9 || *p == 13) {
                    p++;
                }
                continue;
            }
            ((char*)def)[n] = c;
            n++;
            p++;
            while (*p == ' ' || *p == 9 || *p == 13) {
                p++;
            }
        }
        if (n != 0) {
            ((char*)def)[n] = 0;
            CFG_ShadowAddDef(def);
        }
    }

    unsigned long i = 0;
    while (i < lbl_8054DCB4) {
        CFG_tt_ShadowDef* def = (CFG_tt_ShadowDef*)lbl_8054DCB0[i];
        char buf[0x40];

        // BIG_ShadowBranchList[name]: one branch per ';'
        fn_8003C590(buf, lbl_80424010 + 0x108, def);
        char* q = CFG_pz_FindKeywordParam(buf, 0, 0, 0);
        if (q != 0) {
            char* br = (char*)fn_8001CBD8(lbl_804A807C, 0x10);
            memset(br, 0, 0x10);
            unsigned long m = 0;
            for (;;) {
                char c = *q;
                if (c == 0 || c == 10) {
                    break;
                }
                if (c == ';') {
                    br[m] = 0;
                    CFG_ShadowAddBranch(def, (CFG_tt_ShadowBranch*)br);
                    br = (char*)fn_8001CBD8(lbl_804A807C, 0x10);
                    memset(br, 0, 0x10);
                    m = 0;
                    c = ' ';
                }
                if (c == ' ') {
                    q++;
                    while (*q == ' ' || *q == 9 || *q == 13) {
                        q++;
                    }
                    continue;
                }
                br[m] = c;
                m++;
                q++;
                while (*q == ' ' || *q == 9 || *q == 13) {
                    q++;
                }
            }
            if (m != 0) {
                br[m] = 0;
                CFG_ShadowAddBranch(def, (CFG_tt_ShadowBranch*)br);
            }
        }

        // BIG_ShadowRawData[name]: raw bytes copied into def+8
        fn_8003C590(buf, lbl_80424010 + 0x124, def);
        char* r = CFG_pz_FindKeywordParam(buf, 0, 0, 0);
        if (r != 0) {
            unsigned long m = 0;
            while (*r != 0 && *r != 10) {
                def->raw[m] = *r;
                m++;
                r++;
                while (*r == ' ' || *r == 9 || *r == 13) {
                    r++;
                }
            }
        }

        // BIG_ShadowBranchCurr[name]: selects the branch index
        if (def->count != 0) {
            fn_8003C590(buf, lbl_80424010 + 0x13C, def);
            char* t = CFG_pz_FindKeywordParam(buf, 0, 0, 0);
            if (t != 0) {
                unsigned short j = 0;
                for (;;) {
                    if (j >= def->count) {
                        break;
                    }
                    if (STD_strncmp(t, def->branches[j], fn_8003C0FC(def->branches[j])) == 0) {
                        def->index = j;
                        break;
                    }
                    j++;
                }
            } else {
                fn_800068C0(lbl_80424010 + 0x158, def);
            }
        }
        i++;
    }
}

// ---- LOA_b_Init(): create the two LOA hash tables and the swap-reference table -----------------------------------------
long LOA_b_Init() {
    char* b = lbl_804A65D0;
    ((LOA_HashAdr*)(b + 0xC))->Create(0xF, 0xFFFFFFFFUL);
    ((LOA_HashPtr*)(b + 0x34))->Create(0xF, (const void*)0xFFFFFFFFUL);
    return fn_800258C0(b + 0x5C, 4, 0x64, 0) != 0;
}

// ---- TOOhash<Ul, LOA_tt_KeyAdr, 4>::Create(bitCount, emptyKey) ---------------------------------------------------------
template <class K, class V, int N>
void TOOhash<K, V, N>::Create(unsigned long bitCount, K key) {
    unsigned long b = bitCount > 3 ? bitCount : 3;
    unsigned long slots = 1UL << b;
    bits = b;
    mask = slots - 1;
    emptyKey = key;
    if (slots > vec.maxSize) {
        vec.SetMaxSize(slots);
    }
    vec.count = slots;
    for (unsigned long i = 0; i < slots; i++) {
        vec.data[i].key = emptyKey;
    }
    count = 0;
}

// ---- TOOvector<Element, Ul, 0>::SetMaxSize(n): resize the slot array ----------------------------------------------------
// NONMATCHING: 87% return path layout differs (logic follows the asm)
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n == maxSize) {
        return 1;
    }
    if (count > n) {
        count = n;
    }
    T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
    if (n != 0 && p == 0) {
        return 0;
    }
    data = p;
    maxSize = n;
    return 1;
}

// ---- LOA_p_LoadRef(file, ref, count, a3, a4, a5): read the reference table of a file ------------------------------------
// NONMATCHING: 91% buffer selection and virtual-call layout differ (BIG slot 0x78 used as in the asm)
extern "C" unsigned long fn_8003101C(BIG* file, LOA_tt_Ref* ref, unsigned long* count, unsigned long a3, unsigned long a4, unsigned long a5) {
    lbl_8054D0F8 = a5 > 0x1400 ? a5 : 0x1400;
    unsigned long ret = 0;
    unsigned long cur = 0;
    *count = 0;
    i64_ pos;
    pos.hi = 0xFFFFFFFFUL;
    pos.lo = 0xFFFFFFFFUL;
    if (BIG_b_IsBinaryData() == 0) {
        pos = fn_8002B628(file, ref->key);
        if ((unsigned long)(pos.hi + 0x10000) == 0xFFFFFFFFUL) {
            lbl_8054D0F8 = 0xFFFFFFFFUL;
            return 0;
        }
    }
    if (a3 != 0) {
        if (BIG_b_IsBinaryData() == 0) {
            i64_ copy = pos;
            ret = (unsigned long)file->pt_RefsReadFileTmpWPos(copy, count, a4);
            cur = ret;
        }
        if (BIG_b_IsBinaryData() != 0) {
            void* holder = count;
            *count = fn_8002CCDC(&holder, 2, 0, 0);
            if (BIG_b_IsBinaryData() != 0) {
                if (a4 != 0) {
                    unsigned long bytes = *count * 0xC;
                    unsigned long* tbl = fn_802CC540(0);
                    unsigned long hidx = tbl != 0 ? tbl[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
                    void* user = *(void**)(lbl_804A807C + hidx * 0x2C + 0x3C);
                    ret = (unsigned long)fn_800400DC(lbl_804A807C, bytes, user);
                    cur = ret;
                } else {
                    BIG_Ret_* vf = ((BIG_Ret_* (*)(BIG*))((*(void***)file)[0x78 / 4]))(file);
                    if (file->b_RequestTmpBuf(vf->tb, *count * 0xC) == 0) {
                        lbl_8054D0F8 = 0xFFFFFFFFUL;
                        return 0;
                    }
                    vf = ((BIG_Ret_* (*)(BIG*))((*(void***)file)[0x78 / 4]))(file);
                    ret = (unsigned long)vf->tb->data;
                    cur = ret;
                }
                unsigned long n = 0;
                unsigned long off = 0;
                while (n < *count) {
                    Priv_Readref((BIG_tt_Ref_*)((char*)ret + off), (void**)&cur, 2, 0);
                    n++;
                    off += 0xC;
                }
            }
        }
        lbl_8054D0F8 = 0xFFFFFFFFUL;
        return ret;
    }
    if (BIG_b_IsBinaryData() == 0) {
        i64_ copy = pos;
        ret = (unsigned long)fn_8002ACD8(file, &copy, count, 0, 0);
    } else {
        ret = 1;
    }
    if (BIG_b_IsBinaryData() != 0) {
        void* holder = count;
        *count = fn_8002CCDC(&holder, 2, 0, 0);
    }
    lbl_8054D0F8 = 0xFFFFFFFFUL;
    return ret;
}

// ---- LOA_MakeFileRef(key, out, cb, size, flags): queue a reference for LOA_Resolve ---------------------------------------
// NONMATCHING: 98% queue store order
extern "C" void fn_800312A4(unsigned long key, unsigned long* out, void* (*cb)(LOA_tt_Req*), unsigned long size, unsigned long flags) {
    unsigned long k = key;
    if ((flags & 1) == 0) {
        if (key == 0) {
            if (out != 0) {
                *out = 0;
            }
            return;
        }
        k = LOA_h_SwapRef(key);
    }
    if (lbl_8054DCB8 == 0) {
        lbl_8054DCB8 = (char*)fn_800400DC(lbl_804A807C, 0x1D4C0, (void*)2);
    }
    LOA_tt_Req* e = (LOA_tt_Req*)(lbl_8054DCB8 + lbl_8054DCC0 * 0x18);
    e->key = k;
    e->out = out;
    e->cb = (void* (*)(LOA_tt_Req*))cb;
    e->size = size;
    e->flags = flags;
    lbl_8054DCC0 = (lbl_8054DCC0 + 1) % 5000;
}

// ---- LOA_Resolve(file, arg1): drain the request queue, resolving every queued reference -------------------------------
// NONMATCHING: 96% loop layout of the queue drain
void LOA_Resolve(BIG* file, unsigned long arg1) {
    lbl_8054DCC4 = 0;
    unsigned long var29 = 0;
    unsigned long var28 = 0;
    unsigned long idx = lbl_8054DCBC;
    while (idx % 5000 != lbl_8054DCC0) {
        LOA_tt_Req* r = (LOA_tt_Req*)(lbl_8054DCB8 + idx * 0x18);
        r->file = file;
        if ((r->flags & 1) != 0) {
            r->cb(r);
            idx = (lbl_8054DCBC + 1) % 5000;
            lbl_8054DCBC = idx;
        } else if (r->key == 0) {
            fn_800068C0(lbl_804241B8);
            if (r->out != 0) {
                *r->out = 0;
            }
            idx = (lbl_8054DCBC + 1) % 5000;
            lbl_8054DCBC = idx;
        } else {
            if (BIG_b_IsBinaryData() != 0) {
                unsigned long* cursor = &r->key;
                var29 = fn_8002CCDC(&cursor, 2, 0, 0);
                var28 = fn_8002CCDC(&cursor, 2, 0, 0);
            }
            LOA_tt_KeyAdr* hit = LOA_pt_KeySearchAddress(r->key, 0);
            unsigned long val;
            if (hit == 0) {
                if (BIG_b_IsBinaryData() != 0) {
                    while (var29 != r->key) {
                        fn_8002C82C(var28);
                        unsigned long* cursor = &r->key;
                        var29 = fn_8002CCDC(&cursor, 2, 0, 0);
                        var28 = fn_8002CCDC(&cursor, 2, 0, 0);
                    }
                }
                if (BIG_b_IsBinaryData() != 0 && var28 == 0) {
                    val = 0;
                } else {
                    lbl_8054DCC4 = r->key;
                    val = (unsigned long)r->cb(r);
                }
                if (val != 0) {
                    LOA_AddAddress(r->key, (void*)val);
                }
            } else {
                if (arg1 == 0) {
                    hit->refs += 1;
                }
                val = hit->addr;
                if (BIG_b_IsBinaryData() != 0) {
                    fn_8002C82C(var28);
                }
            }
            if (r->out != 0) {
                *r->out = val;
            }
            BIG_Throttle();
            idx = (lbl_8054DCBC + 1) % 5000;
            lbl_8054DCBC = idx;
        }
    }
    lbl_8054DCBC = 0;
    lbl_8054DCC0 = 0;
    lbl_8054DCC4 = 0;
}

// ---- LOA_SubRefToAddress(addr, n): subtract n from the reference count of addr --------------------------------------
void LOA_SubRefToAddress(void* addr, unsigned long n) {
    if (addr != 0) {
        unsigned long idx;
        unsigned long key = LOA_h_AddressSearchKey(addr, &idx);
        if (key != 0) {
            LOA_HashAdr::Element* e = ((LOA_HashAdr*)((char*)&lbl_804A65DC + idx * 0x1C))->getPtrValue(key);
            e->value.refs = e->value.refs - n;
        }
    }
}

// ---- TOOhash<Ul, LOA_tt_KeyAdr, 4>::getPtrValue(key): element of key, or 0 ----------------------------------------------
// NONMATCHING: 88% probe loop and return layout differ
template <class K, class V, int N>
typename TOOhash<K, V, N>::Element* TOOhash<K, V, N>::getPtrValue(K key) {
    if (key != emptyKey) {
        unsigned long i = KeyToIndex(key);
        Element* e = &vec.data[i];
        while (e->key != emptyKey && e->key != key) {
            i = (i + 1) & mask;
            e = &vec.data[i];
        }
        if (e->key != emptyKey) {
            return e;
        }
    }
    return 0;
}

// ---- TOOhash::KeyToIndex: pointer/word hash, masked with the table mask ----------------------------------------------
// NONMATCHING: 94% register allocation in the hash mix
template <class K, class V, int N>
template <class KK>
unsigned long TOOhash<K, V, N>::KeyToIndex(KK key) const {
    unsigned long h = ~(unsigned long)key + ((unsigned long)key << 15);
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    unsigned long a = h << 11;
    unsigned long b = h << 3;
    a += h;
    b += a;
    b ^= b >> 16;
    return mask & b;
}

// ---- LOA_AddRefToAddress(addr, n): add n to the reference count of addr ---------------------------------------------
void LOA_AddRefToAddress(void* addr, long n) {
    if (addr != 0) {
        unsigned long idx;
        unsigned long key = LOA_h_AddressSearchKey(addr, &idx);
        if (key != 0) {
            LOA_HashAdr::Element* e = ((LOA_HashAdr*)((char*)&lbl_804A65DC + idx * 0x1C))->getPtrValue(key);
            e->value.refs = e->value.refs + n;
        }
    }
}

// ---- LOA_u32_GetRefCount(addr): reference count of addr, 0 when unknown ----------------------------------------------
unsigned long LOA_u32_GetRefCount(void* addr) {
    if (addr == 0) {
        return 0;
    }
    unsigned long idx;
    unsigned long key = LOA_h_AddressSearchKey(addr, &idx);
    if (key == 0) {
        return 0;
    }
    LOA_HashAdr::Element* e = ((LOA_HashAdr*)((char*)&lbl_804A65DC + idx * 0x1C))->getPtrValue(key);
    if (e != 0) {
        return e->value.refs;
    }
    return 0;
}
