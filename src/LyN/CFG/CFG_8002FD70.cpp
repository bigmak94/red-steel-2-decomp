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

// BIG_S (open archive): the file name sits at +4
struct BIG_S {
    unsigned long w0;                                                   // +0
    char name[1];                                                       // +4
};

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
extern "C" long lbl_8054DCBC;                                  // queue read index
extern "C" long lbl_8054DCC0;                                  // queue write index
extern "C" unsigned long lbl_8054DCC4;                                  // key being resolved

extern "C" char LOA_go_SwapRef[0x1C];
extern "C" char lbl_804240C0[0x0C];                                     // "<$shadow$>" (the +0xB0 literal of the string pool)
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
extern "C" void fn_8003C164(char* dst, const char* src, unsigned long n);   // strncpy n-1 chars + terminator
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
extern "C" void* fn_8002ACD8(void* self, i64_ pos, unsigned long* outCount, unsigned long useAlloc, unsigned long heapIdx);
extern "C" void fn_80025120(void* go);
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

// (virtual layout as in CFG_8002E0D0.cpp; slot N at 8 + 4*N)
class BIG {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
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
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual BIG_Ret_* vf28();                                           // slot 0x78: the file record

    void* pt_RefsReadFileTmpWPos(const i64_ pos, unsigned long* outCount, unsigned long alloc);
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
// NONMATCHING: 99.2% logic verified; only the order of two preheader instructions differs (target: li stride, li count, mr p; ours: li stride, mr p, li count)
void CFG_GenerateVariableTable(BIG_S* file) {
    char* pool = lbl_80424010;
    unsigned long stride;   // pass 1: longest name so far, then stride = longest + 1 (one register in the original)
    char* table;
    unsigned long off;
    char* v;
    unsigned long i;
    char* p;
    unsigned long count;
    CFG_DestroyVariableTable();
    lbl_8054DCA0 = lbl_8054DC88;
    p = CFG_FindNextVariable();
    stride = 0x400;
    count = 4;
    while (p != 0) {
        stride = stride >= fn_8003C0FC(p) ? stride : fn_8003C0FC(p);
        count++;
        p = CFG_FindNextVariable();
    }
    if (count != 0) {
        table = (char*)fn_80040290(lbl_804A807C, (int)++stride * (int)count);
        memset(table, 0, stride * count);
        lbl_8054DCA0 = lbl_8054DC88;
        p = CFG_FindNextVariable();
        lbl_8054DCA4 = 0;
        off = 0;
        while (p != 0) {
            v = CFG_GetVariable(p);
            if (v != 0) {
                off += fn_8003C0FC(p) + 1;
                off += fn_8003C0FC(v) + 1;
                fn_8003C134(table + lbl_8054DCA4 * stride, p);
                lbl_8054DCA4 += 1;
            }
            p = CFG_FindNextVariable();
        }
        // built-in keys: their values are produced in pass 3
        off += fn_8003C0FC(pool + 0x80) + 1;               // <$execpath$>
        off += fn_8003C0FC(fn_8003D028()) + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, pool + 0x80);
        lbl_8054DCA4 += 1;

        off += fn_8003C0FC(pool + 0x8C) + 1;               // <$currpath$>
        off += fn_8003C0FC(fn_8003D030()) + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, pool + 0x8C);
        lbl_8054DCA4 += 1;

        off += fn_8003C0FC(pool + 0xA0) + 1;               // <$projectpath$>
        off += fn_8003C0FC(fn_8003D038(file->name)) + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, pool + 0xA0);
        lbl_8054DCA4 += 1;

        off += fn_8003C0FC(pool + 0xB0) + 1;               // <$shadow$>
        off += fn_8003C0FC(fn_8003D038(file->name)) + fn_8003C0FC(pool + 0xBC) + 1;
        fn_8003C134(table + lbl_8054DCA4 * stride, pool + 0xB0);
        lbl_8054DCA4 += 1;

        fn_8003DF10(table, lbl_8054DCA4, stride, STD_strcmp);

        lbl_8054DCAC = (char*)fn_8001CBD8(lbl_804A807C, off);
        memset(lbl_8054DCAC, 0, off);
        lbl_8054DCA8 = (char*)fn_8001CBD8(lbl_804A807C, lbl_8054DCA4 * 8);
        memset(lbl_8054DCA8, 0, lbl_8054DCA4 * 8);

        p = lbl_8054DCAC;
        for (i = 0; i < lbl_8054DCA4; i++) {
            ((CFG_VarRec*)lbl_8054DCA8)[i].key = p;
            fn_8003C134(p, table + i * stride);
            p += fn_8003C0FC(p) + 1;
            ((CFG_VarRec*)lbl_8054DCA8)[i].value = p;
            if (STD_strcmp(((CFG_VarRec*)lbl_8054DCA8)[i].key, pool + 0x80) == 0) {
                fn_8003C134(p, fn_8003D028());
            } else if (STD_strcmp(((CFG_VarRec*)lbl_8054DCA8)[i].key, pool + 0x8C) == 0) {
                fn_8003C134(p, fn_8003D030());
            } else if (STD_strcmp(((CFG_VarRec*)lbl_8054DCA8)[i].key, pool + 0xA0) == 0) {
                fn_8003C134(p, fn_8003D038(file->name));
            } else if (STD_strcmp(((CFG_VarRec*)lbl_8054DCA8)[i].key, pool + 0xB0) == 0) {
                fn_8003C134(p, fn_8003D038(file->name));
                STD_strcat(p, pool + 0xBC);
            } else {
                fn_8003C134(p, CFG_GetVariable(((CFG_VarRec*)lbl_8054DCA8)[i].key));
            }
            p += fn_8003C0FC(p) + 1;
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
// Note: fn_8003C164 terminates the copied key at o[7], so the ".$hd$.<name>" tail written after it is not part
// of the resulting C string (as in the original).
extern "C" char* fn_800302C8(char* path) {
    if (*path == '<') {
        if (STD_strncmp(path, lbl_804240C0, fn_8003C0FC(lbl_804240C0)) == 0) {
            char* ret;
            char* base = CFG_QuickGetVariable(lbl_804240C0);
            if (base == 0) {
                ret = path;
            } else {
                fn_8003C134(lbl_804A61D0, base);
                char* rest = path + fn_8003C0FC(lbl_804240C0);
                STD_strcat(lbl_804A61D0, rest);
                char* dot = fn_8003C0F4(lbl_804A61D0, '.');
                if (dot == 0) {
                    ret = lbl_804A61D0;
                } else {
                    unsigned long i;
                    for (i = 0; i < lbl_8054DCB4; i++) {
                        if (STD_strcmpi(dot + 1, lbl_8054DCB0[i]) == 0) {
                            if (((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->branches != 0) {
                                // <$shadow$>/...$...name.ext: put the selected branch in place of the '$' part
                                char* dollar = fn_8003C0BC(lbl_804A61D0, '$');
                                if (dollar == 0) {
                                    ret = lbl_804A61D0;
                                    goto done;
                                }
                                fn_8003C134(dollar, ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->branches[((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->index]);
                                STD_strcat(dollar, lbl_8054F324);
                                STD_strcat(dollar, lbl_8054DCB0[i]);
                            } else {
                                // no branch: rebuild the path as <$shadow$>/k0k1/k6k7/<8 chars>.$hd$.<name>
                                char* ext;
                                if (lbl_804A61D0[0] == '.') {
                                    ext = fn_8003C0BC(lbl_804A61D0 + 1, '.');
                                } else {
                                    ext = fn_8003C0BC(lbl_804A61D0, '.');
                                }
                                if (ext == 0) {
                                    ret = lbl_804A61D0;
                                    goto done;
                                }
                                if (STD_strncmp(ext, lbl_8054F328, 6) == 0) {
                                    ret = lbl_804A61D0;
                                    goto done;
                                }
                                char* src = ext + 2;
                                fn_8003C134(lbl_804A61D0, CFG_QuickGetVariable(lbl_804240C0));
                                STD_strcat(lbl_804A61D0, lbl_8054F330);
                                char* o = lbl_804A61D0 + fn_8003C0FC(lbl_804A61D0);
                                *o++ = src[0];
                                *o++ = src[1];
                                *o++ = '/';
                                *o++ = src[6];
                                *o++ = src[7];
                                *o++ = '/';
                                fn_8003C164(o, src, 8);
                                o += 8;
                                *o++ = '.';
                                *o++ = '$';
                                *o++ = 'h';
                                *o++ = 'd';
                                *o++ = '$';
                                *o++ = '.';
                                src += 9;
                                while (*src != 0 && *src != '$' && *src != '.') {
                                    *o++ = *src++;
                                }
                                *o = 0;
                            }
                            break;
                        }
                    }
                    ret = lbl_804A61D0;
                }
            }
        done:
            return ret;
        }
        // not a shadow path: <name>rest -> value of <name> followed by rest
        char* orig = path;
        char* dst = lbl_804A5DD0;
        while (*path != 0 && *path != '>') {
            *dst++ = *path++;
        }
        *dst = *path;
        if (*path++ == 0) {
            return orig;
        }
        dst[1] = 0;
        char* v = CFG_QuickGetVariable(lbl_804A5DD0);
        if (v == 0) {
            return orig;
        }
        fn_8003C134(lbl_804A5DD0, v);
        STD_strcat(lbl_804A5DD0, path);
        return lbl_804A5DD0;
    }
    return path;
}

// ---- CFG_ShadowAddDef(def): append a shadow definition to lbl_8054DCB0 -----------------------------------------------
void CFG_ShadowAddDef(CFG_tt_ShadowDef* def) {
    char** table;
    if (lbl_8054DCB0 != 0) {
        table = (char**)fn_800404E8(lbl_804A807C, lbl_8054DCB0, (lbl_8054DCB4 + 1) * 4);
        lbl_8054DCB0 = table;
    } else {
        table = (char**)fn_8001CBD8(lbl_804A807C, 4);
        lbl_8054DCB0 = table;
    }
    table[lbl_8054DCB4++] = (char*)def;
}

// ---- CFG_ShadowAddBranch(def, branch): append a branch string to a shadow definition -----------------------------------
void CFG_ShadowAddBranch(CFG_tt_ShadowDef* def, CFG_tt_ShadowBranch* branch) {
    if (def->branches != 0) {
        def->branches = (char**)fn_800404E8(lbl_804A807C, def->branches, (def->count + 1) * 4);
    } else {
        def->branches = (char**)fn_8001CBD8(lbl_804A807C, 4);
    }
    def->branches[def->count++] = (char*)branch;
}

// ---- CFG_DestroyShadowTable(): free every shadow definition, its branches and lbl_8054DCB0 ------------------------------
void CFG_DestroyShadowTable() {
    unsigned long i = 0;
    while (i < lbl_8054DCB4) {
        unsigned long j = 0;
        while (j < ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->count) {
            fn_800403C4(lbl_804A807C, ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->branches[j]);
            j++;
        }
        CFG_tt_ShadowDef* def = (CFG_tt_ShadowDef*)lbl_8054DCB0[i];
        if (def->branches != 0) {
            fn_800403C4(lbl_804A807C, def->branches);
        }
        ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->branches = 0;
        fn_800403C4(lbl_804A807C, lbl_8054DCB0[i]);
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
void CFG_AddSwapRef(char* name) {
    unsigned long v;
    unsigned long flag;
    char buf[0x80];
    fn_8003C590(buf, lbl_804240E8, name);
    unsigned long key = STD_atox(name);
    v = (unsigned long)CFG_GetKey(buf, &flag);
    if (flag != 0) {
        fn_80025B18(LOA_go_SwapRef, key, &v);
    }
}

// ---- CFG_ReadSwapRef(): read the BIG_SwapRefList keyword, one name per ';' ---------------------------------------------
void CFG_ReadSwapRef() {
    fn_80025120(LOA_go_SwapRef);
    char* p = CFG_pz_FindKeywordParam(lbl_804240F8, 0, 0, 0);
    if (p != 0) {
        char buf[0x40];
        unsigned long n = 0;
        char c;
        while ((c = *p) != 0 && c != 10) {
            if (c == ';') {
                buf[n] = 0;
                CFG_AddSwapRef(buf);
                n = 0;
            } else if (c != ' ') {
                buf[n++] = c;
            }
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
void CFG_GenerateShadowTable() {
    char* t;
    CFG_tt_ShadowDef* def;
    char* pool;
    unsigned long i;
    char* r;
    unsigned long j;
    char* br;
    char* q;
    char* p;
    char c;
    unsigned long n;
    pool = lbl_80424010;
    CFG_DestroyShadowTable();
    p = CFG_pz_FindKeywordParam(pool + 0xF8, 0, 0, 0);           // BIG_ShadowList
    if (p == 0) {
        return;
    }
    {
        def = (CFG_tt_ShadowDef*)fn_8001CBD8(lbl_804A807C, 0x18);
        memset(def, 0, 0x18);
        n = 0;
        while ((c = *p) != 0 && c != 10) {
            if (c == ';') {
                def->name[n] = 0;
                CFG_ShadowAddDef(def);
                def = (CFG_tt_ShadowDef*)fn_8001CBD8(lbl_804A807C, 0x18);
                memset(def, 0, 0x18);
                n = 0;
            } else if (c != ' ') {
                def->name[n++] = c;
            }
            p++;
            while (*p == ' ' || *p == 9 || *p == 13) {
                p++;
            }
        }
        if (n != 0) {
            def->name[n] = 0;
            CFG_ShadowAddDef(def);
        }
    }

    i = 0;
    while (i < lbl_8054DCB4) {
        char buf[0x80];

        // BIG_ShadowBranchList[name]: one branch per ';'
        fn_8003C590(buf, pool + 0x108, lbl_8054DCB0[i]);
        q = CFG_pz_FindKeywordParam(buf, 0, 0, 0);
        if (q != 0) {
            br = (char*)fn_8001CBD8(lbl_804A807C, 0x10);
            memset(br, 0, 0x10);
            unsigned long m = 0;
            while ((c = *q) != 0 && c != 10) {
                if (c == ';') {
                    br[m] = 0;
                    CFG_ShadowAddBranch((CFG_tt_ShadowDef*)lbl_8054DCB0[i], (CFG_tt_ShadowBranch*)br);
                    br = (char*)fn_8001CBD8(lbl_804A807C, 0x10);
                    memset(br, 0, 0x10);
                    m = 0;
                } else if (c != ' ') {
                    br[m++] = c;
                }
                q++;
                while (*q == ' ' || *q == 9 || *q == 13) {
                    q++;
                }
            }
            if (m != 0) {
                br[m] = 0;
                CFG_ShadowAddBranch((CFG_tt_ShadowDef*)lbl_8054DCB0[i], (CFG_tt_ShadowBranch*)br);
            }
        }

        // BIG_ShadowRawData[name]: raw bytes copied into def+8
        fn_8003C590(buf, pool + 0x124, lbl_8054DCB0[i]);
        r = CFG_pz_FindKeywordParam(buf, 0, 0, 0);
        if (r != 0) {
            unsigned long m = 0;
            while ((c = *r) != 0 && c != 10) {
                ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->raw[m++] = c;
                r++;
                while (*r == ' ' || *r == 9 || *r == 13) {
                    r++;
                }
            }
        }

        // BIG_ShadowBranchCurr[name]: selects the branch index
        if (((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->count != 0) {
            fn_8003C590(buf, pool + 0x13C, lbl_8054DCB0[i]);
            t = CFG_pz_FindKeywordParam(buf, 0, 0, 0);
            if (t != 0) {
                j = 0;
                while (j < ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->count) {
                    if (STD_strncmp(t, ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->branches[j], fn_8003C0FC(((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->branches[j])) == 0) {
                        ((CFG_tt_ShadowDef*)lbl_8054DCB0[i])->index = (unsigned short)j;
                        break;
                    }
                    j++;
                }
            } else {
                fn_800068C0(pool + 0x158, lbl_8054DCB0[i]);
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
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return 0;
        }
        data = p;
        maxSize = n;
    }
    return 1;
}

// ---- LOA_p_LoadRef(file, ref, count, a3, a4, a5): read the reference table of a file ------------------------------------
extern "C" unsigned long fn_8003101C(BIG* file, LOA_tt_Ref* ref, unsigned long* count, unsigned long a3, unsigned long a4, unsigned long a5) {
    unsigned long bytes;
    unsigned long ret;
    unsigned long cur;
    void* holder;
    unsigned long key;
    i64_ pos;
    lbl_8054D0F8 = a5 > 0x1400 ? a5 : 0x1400;
    cur = 0;
    ret = 0;
    *count = 0;
    pos.lo = 0xFFFFFFFFUL;
    key = ref->key;
    pos.hi = 0xFFFFFFFFUL;
    if (BIG_b_IsBinaryData() == 0) {
        pos = fn_8002B628(file, key);
        if (pos.hi == 0xFFFFFFFFUL) {
            lbl_8054D0F8 = 0xFFFFFFFFUL;
            return 0;
        }
    }
    if (a3 != 0) {
        if (BIG_b_IsBinaryData() == 0) {
            ret = cur = (unsigned long)file->pt_RefsReadFileTmpWPos(pos, count, a4);
        }
        if (BIG_b_IsBinaryData() != 0) {
            holder = count;
            *count = fn_8002CCDC(&holder, 2, 0, 0);
            if (BIG_b_IsBinaryData() != 0) {
                if (a4 != 0) {
                    bytes = *count * 0xC;
                    unsigned long* t = fn_802CC540(0);
                    char* heap = lbl_804A807C;
                    ret = cur = (unsigned long)fn_800400DC(heap, bytes, *(void**)(heap + (t != 0 ? t[*(unsigned long*)(heap + 0x388)] : 0) * 0x2c + 0x3c));
                } else {
                    BIG_Ret_* r = file->vf28();
                    if (!file->b_RequestTmpBuf(r->tb, *count * 0xC)) {
                        lbl_8054D0F8 = 0xFFFFFFFFUL;
                        return 0;
                    }
                    r = file->vf28();
                    ret = (unsigned long)r->tb->data;
                    cur = ret;
                }
            }
            unsigned long n;
            unsigned long off;
            for (n = 0, off = 0; n < *count; n++, off += 0xC) {
                Priv_Readref((BIG_tt_Ref_*)((char*)ret + off), (void**)&cur, 2, 0);
            }
        }
    } else {
        if (BIG_b_IsBinaryData() == 0) {
            ret = (unsigned long)fn_8002ACD8(file, pos, count, 0, 0);
        } else {
            ret = 1;
        }
        if (BIG_b_IsBinaryData() != 0) {
            holder = count;
            *count = fn_8002CCDC(&holder, 2, 0, 0);
        }
    }
    lbl_8054D0F8 = 0xFFFFFFFFUL;
    return ret;
}

// ---- LOA_MakeFileRef(key, out, cb, size, flags): queue a reference for LOA_Resolve ---------------------------------------
extern "C" void fn_800312A4(unsigned long key, unsigned long* out, void* (*cb)(LOA_tt_Req*), unsigned long size, unsigned long flags) {
    if ((flags & 1) == 0) {
        if (key == 0) {
            if (out != 0) {
                *out = 0;
            }
            return;
        }
        key = LOA_h_SwapRef(key);
    }
    if (lbl_8054DCB8 == 0) {
        lbl_8054DCB8 = (char*)fn_800400DC(lbl_804A807C, 0x1D4C0, (void*)2);
    }
    LOA_tt_Req* e = (LOA_tt_Req*)(lbl_8054DCB8 + lbl_8054DCC0 * 0x18);
    e->key = key;
    e->out = out;
    e->cb = (void* (*)(LOA_tt_Req*))cb;
    e->size = size;
    e->flags = flags;
    lbl_8054DCC0 = (lbl_8054DCC0 + 1) % 5000;
}

// ---- LOA_Resolve(file, arg1): drain the request queue, resolving every queued reference -------------------------------
void LOA_Resolve(BIG* file, unsigned long arg1) {
    lbl_8054DCC4 = 0;
    unsigned long var29 = 0;
    unsigned long var28 = 0;
    unsigned long* cursor;
    while (lbl_8054DCBC % 5000 != lbl_8054DCC0) {
        LOA_tt_Req* r = (LOA_tt_Req*)(lbl_8054DCB8 + lbl_8054DCBC * 0x18);
        r->file = file;
        if ((r->flags & 1) != 0) {
            r->cb(r);
            lbl_8054DCBC = (lbl_8054DCBC + 1) % 5000;
        } else if (r->key == 0) {
            fn_800068C0(lbl_804241B8);
            if (r->out != 0) {
                *r->out = 0;
            }
            lbl_8054DCBC = (lbl_8054DCBC + 1) % 5000;
        } else {
            if (BIG_b_IsBinaryData() != 0) {
                cursor = &r->key;
                var29 = fn_8002CCDC(&cursor, 2, 0, 0);
                var28 = fn_8002CCDC(&cursor, 2, 0, 0);
            }
            LOA_tt_KeyAdr* hit = LOA_pt_KeySearchAddress(r->key, 0);
            unsigned long val;
            if (hit == 0) {
                if (BIG_b_IsBinaryData() != 0) {
                    while (var29 != r->key) {
                        fn_8002C82C(var28);
                        cursor = &r->key;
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
            lbl_8054DCBC = (lbl_8054DCBC + 1) % 5000;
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
// (same body as in CFG_800317FC.cpp)
template <class K, class V, int N>
typename TOOhash<K, V, N>::Element* TOOhash<K, V, N>::getPtrValue(K key) {
    if (key != emptyKey) {
        Element* e;
        Element* d;
        K empty;
        unsigned long i = KeyToIndex(key);
        empty = emptyKey;
        d = vec.data;
        e = &d[i];
        while (e->key != empty && e->key != key) {
            i = (i + 1) & mask;
            e = &d[i];
        }
        Element* r = (e->key != empty) ? e : 0;
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

// ---- TOOhash::KeyToIndex: pointer/word hash, masked with the table mask ----------------------------------------------
// Thomas Wang's 32-bit integer hash
template <class K, class V, int N>
template <class KK>
unsigned long TOOhash<K, V, N>::KeyToIndex(KK key) const {
    unsigned long k = (unsigned long)key;
    k = ~k + (k << 15);
    k = k ^ (k >> 12);
    k = k + (k << 2);
    k = k ^ (k >> 4);
    k = (k + (k << 3)) + (k << 11);
    k = k ^ (k >> 16);
    return mask & k;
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
